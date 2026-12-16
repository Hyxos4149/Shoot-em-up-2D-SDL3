#include "Jeu.h"
#include <algorithm>
#include <utility>

void Jeu::jouer() {
    recommencer();
    ecran = Ecran::Jeu;
}

void Jeu::pause() {
    if (ecran == Ecran::Jeu) ecran = Ecran::Pause;
}

void Jeu::reprendre() {
    if (ecran == Ecran::Pause) ecran = Ecran::Jeu;
}

void Jeu::menu() {
    recommencer();
    ecran = Ecran::Menu;
}

void Jeu::espace() {
    if (ecran != Ecran::Jeu) return;
    if (phase == Phase::Victoire || phase == Phase::Defaite) {
        recommencer();
        return;
    }
    joueur.tirer(missiles);
    phase = Phase::EnVol;
}

void Jeu::avancer(double secondes, int dx, int dy) {
    if (ecran != Ecran::Jeu) return;
    if (phase == Phase::Victoire || phase == Phase::Defaite || vagueCourante >= vagues.size()) return;

    // --- Joueur ---
    joueur.deplacer(secondes, dx, dy, largeurEcran, limiteHaut, limiteBas);

    // --- Contact joueur / ennemis ---
    bool enContact = false;
    for (const Enemy& e : ennemis) {
        if (joueur.touche(e)) {
            enContact = true;
            break;
        }
    }
    joueur.mettreAJourContact(enContact);
    if (joueur.estMort()) {
        missiles.clear();
        phase = Phase::Defaite;
        return;
    }

    // --- Apparition des ennemis de la vague en cours ---
    const std::vector<Apparition>& apparitions = vagues[vagueCourante].apparitions;
    tempsVague += secondes;
    while (prochaine < apparitions.size() && apparitions[prochaine].delai <= tempsVague) {
        const Apparition& a = apparitions[prochaine++];
        ennemis.emplace_back(a.position, a.parametre, a.pv, a.type, a.sprite);
    }

    // --- Descente des ennemis ---
    for (Enemy& e : ennemis) {
        e.avancer(secondes);
    }

    // --- Missiles : déplacement, sortie d'écran, collisions ---
    for (std::size_t i = 0; i < missiles.size(); ) {
        missiles[i].avancer(secondes);
        bool detruit = missiles[i].horsEcran(largeurEcran, hauteurEcran);

        for (Enemy& e : ennemis) {
            if (detruit) break;
            if (missiles[i].touche(e)) {
                e.subirDegats();
                detruit = true;
            }
        }

        if (detruit) missiles.erase(missiles.begin() + i);
        else ++i;
    }

    // --- Score : 1 point par ennemi tué par le joueur (pas ceux sortis par le bas) ---
    for (const Enemy& e : ennemis) {                                  // CHANGÉ
        if (e.estMort()) ++score;                                     // CHANGÉ
    }                                                                 // CHANGÉ

    // --- Suppression des ennemis morts ou sortis par le bas ---
    ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), [](const Enemy& e) {
        return e.estMort() || e.estSortiBas(hauteurEcran);
        }), ennemis.end());

    // --- Vague terminée ---
    if (prochaine >= apparitions.size() && ennemis.empty()) {
        ++vagueCourante;
        prochaine = 0;
        tempsVague = 0;
        if (vagueCourante >= vagues.size()) {
            missiles.clear();
            phase = Phase::Victoire;
        }
    }
}

void Jeu::recommencer() {
    const bool etaitDefaite = (phase == Phase::Defaite);              // CHANGÉ
    const int scoreConserve = etaitDefaite ? 0 : score;               // CHANGÉ
    std::vector<Vague> sauvegarde = std::move(vagues);
    const Ecran ecranActuel = ecran;
    *this = Jeu{};
    vagues = std::move(sauvegarde);
    ecran = ecranActuel;
    score = scoreConserve;                                            // CHANGÉ
}