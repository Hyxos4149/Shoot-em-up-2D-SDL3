#include "vagues.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <utility>

namespace {

std::string nomSeul(const std::string& chemin) {
    const std::size_t pos = chemin.find_last_of("/\\");
    return (pos == std::string::npos) ? chemin : chemin.substr(pos + 1);
}

} // namespace

bool chargerVague(const std::string& chemin, Vague& vague, std::string& erreur) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        erreur = "Impossible d'ouvrir " + nomSeul(chemin);
        return false;
    }

    vague.apparitions.clear();
    const std::string nom = nomSeul(chemin);
    std::string ligne;
    int numero = 0;

    while (std::getline(fichier, ligne)) {
        ++numero;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();

        const std::size_t diese = ligne.find('#');
        if (diese != std::string::npos) ligne.erase(diese);

        const std::string lieu = nom + " ligne " + std::to_string(numero) + " : ";
        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) continue; // ligne vide ou commentaire

        Apparition a{};
        if (mot == "asteroide")      a.type = TypeEnnemi::Asteroide;
        else if (mot == "planete")   a.type = TypeEnnemi::Planete;
        else if (mot == "etoile")    a.type = TypeEnnemi::Etoile;
        else if (mot == "trounoir")  a.type = TypeEnnemi::TrouNoir;
        else {
            erreur = lieu + "type inconnu \"" + mot + "\".";
            return false;
        }

        if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite)) {
            erreur = lieu + mot + " attend : delai x y pv sprite.";
            return false;
        }
        if (a.delai < 0.0) {
            erreur = lieu + "delai negatif interdit.";
            return false;
        }
        if (a.position.x < 0.0 || a.position.x > 450.0) {
            erreur = lieu + "x hors ecran (attendu entre 0 et 450).";
            return false;
        }
        if (a.position.y < -150.0 || a.position.y > 740.0) {
            erreur = lieu + "y hors limites (attendu entre -150 et 740).";
            return false;
        }
        if (a.pv <= 0) {
            erreur = lieu + "pv invalide (doit etre > 0).";
            return false;
        }
        if (a.sprite < 0) {
            erreur = lieu + "numero de sprite negatif.";
            return false;
        }

        vague.apparitions.push_back(a);
    }

    if (vague.apparitions.empty()) {
        erreur = nom + " : aucun ennemi defini.";
        return false;
    }

    // Tri stable par délai : conserve l'ordre du fichier pour les apparitions simultanées
    std::stable_sort(vague.apparitions.begin(), vague.apparitions.end(),
                     [](const Apparition& a, const Apparition& b) {
                         return a.delai < b.delai;
                     });

    return true;
}

bool chargerVagues(const std::string& dossier, std::vector<Vague>& vagues, std::string& erreur) {
    vagues.clear();
    erreur.clear();

    for (int numero = 1; ; ++numero) {
        const std::string chemin = dossier + "vague" + std::to_string(numero) + ".txt";
        if (!std::ifstream(chemin)) break;

        Vague vague;
        if (!chargerVague(chemin, vague, erreur)) {
            vagues.clear();
            return false;
        }
        vagues.push_back(std::move(vague));
    }

    if (vagues.empty()) {
        erreur = "Aucun fichier vague1.txt dans assets/vagues/.";
        return false;
    }
    return true;
}