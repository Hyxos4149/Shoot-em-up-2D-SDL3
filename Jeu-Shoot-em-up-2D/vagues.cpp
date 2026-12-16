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

        // Supprime les commentaires (tout ce qui suit un #)
        const std::size_t diese = ligne.find('#');
        if (diese != std::string::npos) ligne.erase(diese);

        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) continue;          // ligne vide

        if (mot != "planete" && mot != "asteroide" && mot != "trounoir" && mot != "etoile") {
            erreur = lieu + "mot inconnu \"" + mot + "\"";
            return false;
        }else if (mot == "planete") {
            Apparition a{};
            a.type = TypeEnnemi::Planete;
            a.vitesseY = 0;                      // les planètes ne bougent pas pour l'instant
            if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite >> a.vitesseY)) {
                erreur = lieu + "planete attend : delai x y pv sprite vitesseY";
                return false;
            }
            vague.apparitions.push_back(a);
        }else if (mot == "asteroide") {
            Apparition a{};
            a.type = TypeEnnemi::Asteroide;
            a.vitesseY = 0;                      // les planètes ne bougent pas pour l'instant
            if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite >> a.vitesseY)) {
                erreur = lieu + "asteroide attend : delai x y pv sprite vitesseY";
                return false;
            }
            vague.apparitions.push_back(a);
        }else if (mot == "etoile") {
            Apparition a{};
            a.type = TypeEnnemi::Etoile;
            a.vitesseY = 0;                      // les planètes ne bougent pas pour l'instant
            if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite >> a.vitesseY)) {
                erreur = lieu + "etoile attend : delai x y pv sprite vitesseY";
                return false;
            }
            vague.apparitions.push_back(a);
        }else if (mot == "trounoir") {
            Apparition a{};
            a.type = TypeEnnemi::TrouNoir;
            a.vitesseY = 0;                      // les planètes ne bougent pas pour l'instant
            if (!(flux >> a.delai >> a.position.x >> a.position.y >> a.pv >> a.sprite >> a.vitesseY)) {
                erreur = lieu + "trounoir attend : delai x y pv sprite vitesseY";
                return false;
            }
            vague.apparitions.push_back(a);
        }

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
        if (!std::ifstream(chemin)) break;     // plus de fichier : fin du chargement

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