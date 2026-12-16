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

// ajouter png du boss et intégrer les 2 phases

void Jeu::espace() {
    if (ecran != Ecran::Jeu) return;
    if (phase == Phase::Victoire || phase == Phase::Defaite) { recommencer(); return; }
    constexpr double decalage = 14;
    Missile gauche;
    gauche.centre = { joueur.disque.centre.x - decalage, joueur.disque.centre.y };
    gauche.vitesse = { 0, -360 };
    gauche.rayon = 25;

    Missile droite = gauche;
    droite.centre.x = joueur.disque.centre.x + decalage;

    missiles.push_back(gauche);
    missiles.push_back(droite);
    phase = Phase::EnVol;
}

void Jeu::avancer(double secondes, int dx, int dy) {
    if (ecran != Ecran::Jeu) return;   // menu ou pause : rien ne bouge
    if (phase == Phase::Victoire || phase == Phase::Defaite || vagueCourante >= vagues.size()) return;

    // --- Joueur (MODIF : déplacement sur tout l'écran, au-dessus du HUD) ---
    const double norme = std::hypot(dx, dy);
    if (norme > 0) {
        orientation = { dx / norme, dy / norme };
        joueur.disque.centre.x = std::clamp(joueur.disque.centre.x + orientation.x * 190 * secondes,
            joueur.disque.rayon, largeurEcran - joueur.disque.rayon);
        joueur.disque.centre.y = std::clamp(joueur.disque.centre.y + orientation.y * 190 * secondes,
            limiteHaut + joueur.disque.rayon, limiteBas - joueur.disque.rayon);
    }
    for (Ennemi& e : ennemis) {
        // --- Contact avec un ennemi : un seul coup par contact ---
        bool enContact = false;
        for (const Ennemi& e : ennemis) {
            const double distJoueur = std::hypot(joueur.disque.centre.x - e.corps.centre.x,
                                                 joueur.disque.centre.y - e.corps.centre.y);
            if (distJoueur < joueur.disque.rayon + e.corps.rayon) {
                enContact = true;
                break;                   // un seul ennemi suffit à savoir qu'on est touché
            }
        }
        if (enContact && !joueurTouche) --joueur.pv;   // le coup n'est donné qu'à l'entrée
        joueurTouche = enContact;                      // on mémorise l'état pour l'image suivante
        if (joueur.pv <= 0) { missiles.clear(); phase = Phase::Defaite; return; }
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
            const double distMissile = std::hypot(missiles[i].centre.x - e.corps.centre.x,
                missiles[i].centre.y - e.corps.centre.y);
            if (distMissile <= missiles[i].rayon + e.corps.rayon) {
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