#include "vagues.h"
#include <fstream>
#include <sstream>
#include <utility>

bool chargerVague(const std::string& chemin, Vague& vague, std::string& erreur) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        erreur = "Impossible d'ouvrir " + chemin;
        return false;
    }

    vague.apparitions.clear();
    std::string ligne;
    int numero = 0;
    while (std::getline(fichier, ligne)) {
        ++numero;
        const std::string lieu = chemin + ", ligne " + std::to_string(numero) + " : ";

        const std::size_t diese = ligne.find('#');
        if (diese != std::string::npos) ligne.erase(diese);

        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) continue;   // ligne vide

        Apparition a{};
        if (mot == "planete")   a.type = TypeEnnemi::Planete;
        else if (mot == "asteroide") a.type = TypeEnnemi::Asteroide;
        else if (mot == "etoile")    a.type = TypeEnnemi::Etoile;
        else if (mot == "trounoir")  a.type = TypeEnnemi::TrouNoir;
        else {
            erreur = lieu + "mot inconnu \"" + mot + "\"";
            return false;
        }

        if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite >> a.parametre)) {   // CHANGÉ
            erreur = lieu + mot + " attend : delai x y pv sprite parametre";                              // CHANGÉ
            return false;
        }
        vague.apparitions.push_back(a);
    }

    if (vague.apparitions.empty()) {
        erreur = "Aucun ennemi dans " + chemin;
        return false;
    }
    return true;
}

bool chargerVagues(const std::string& dossier, std::vector<Vague>& vagues, std::string& erreur) {
    vagues.clear();
    for (int numero = 1; ; ++numero) {
        const std::string chemin = dossier + "vague" + std::to_string(numero) + ".txt";
        if (!std::ifstream(chemin)) break;

        Vague vague;
        if (!chargerVague(chemin, vague, erreur)) return false;
        vagues.push_back(std::move(vague));
    }

    if (vagues.empty()) {
        erreur = "Aucun fichier vague1.txt dans " + dossier;
        return false;
    }
    return true;
}