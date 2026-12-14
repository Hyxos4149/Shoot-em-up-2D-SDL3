#include "Jeu.h"
#include <algorithm>
#include <cmath>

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
    recommencer();          // on abandonne la partie (pas de sauvegarde)
    ecran = Ecran::Menu;
}

void Jeu::espace() {
    if (ecran != Ecran::Jeu) return;
    if (phase == Phase::Victoire) { recommencer(); return; }

    constexpr double decalage = 14;
    Missile gauche;
    gauche.centre = { joueur.centre.x - decalage, joueur.centre.y };
    gauche.vitesse = { 0, -360 };
    gauche.rayon = 25;

    Missile droite = gauche;
    droite.centre.x = joueur.centre.x + decalage;

    missiles.push_back(gauche);
    missiles.push_back(droite);
    phase = Phase::EnVol;
}

void Jeu::avancer(double secondes, int dx, int dy) {
    if (ecran != Ecran::Jeu) return;   // menu ou pause : rien ne bouge
    if (phase == Phase::Victoire || vagueCourante >= vagues.size()) return;

    // --- Joueur (MODIF : déplacement sur tout l'écran, au-dessus du HUD) ---
    const double norme = std::hypot(dx, dy);
    if (norme > 0) {
        orientation = { dx / norme, dy / norme };
        joueur.centre.x = std::clamp(joueur.centre.x + orientation.x * 190 * secondes,
            joueur.rayon, largeurEcran - joueur.rayon);
        joueur.centre.y = std::clamp(joueur.centre.y + orientation.y * 190 * secondes,
            limiteHaut + joueur.rayon, limiteBas - joueur.rayon);
    }

    // --- Apparition des ennemis de la vague en cours ---
    const std::vector<Apparition>& apparitions = vagues[vagueCourante].apparitions;
    tempsVague += secondes;
    while (prochaine < apparitions.size() && apparitions[prochaine].delai <= tempsVague) {
        const Apparition& a = apparitions[prochaine++];
        ennemis.push_back({ { a.position, rayonEnnemies }, a.vitesseY, a.pv, a.type, a.sprite });
    }

    // --- Descente des ennemis ---
    for (Ennemi& e : ennemis) e.corps.centre.y += e.vitesseY * secondes;

    // --- Missiles : avance, sortie d'écran, collision ---
    for (std::size_t i = 0; i < missiles.size(); ) {
        bool detruit = piste.avancer(missiles[i], secondes) == Contact::Sortie;
        for (Ennemi& e : ennemis) {
            if (detruit) break;
            const double distance = std::hypot(missiles[i].centre.x - e.corps.centre.x,
                missiles[i].centre.y - e.corps.centre.y);
            if (distance <= missiles[i].rayon + e.corps.rayon) {
                --e.pv;
                detruit = true;
            }
        }
        if (detruit) missiles.erase(missiles.begin() + i);
        else ++i;
    }

    // --- Retire les ennemis morts ou sortis par le bas ---
    ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), [](const Ennemi& e) {
        return e.pv <= 0 || e.corps.centre.y - e.corps.rayon > hauteurEcran;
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
    std::vector<Vague> sauvegarde = std::move(vagues);  // garde les vagues chargées
    const Ecran ecranActuel = ecran;                    // garde l'écran courant
    *this = Jeu{};
    vagues = std::move(sauvegarde);
    ecran = ecranActuel;
}