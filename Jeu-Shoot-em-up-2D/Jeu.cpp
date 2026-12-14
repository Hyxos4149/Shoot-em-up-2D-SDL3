#include "Jeu.h"
#include <algorithm>
#include <cmath>
#include <iostream>

void Jeu::rappeler() {
    if (phase == Phase::Victoire) return;
    missiles.clear();
    phase = Phase::Pret;
}

void Jeu::espace() {
    if (phase == Phase::Victoire) {
        recommencer();
        return;
    }

    constexpr double decalage = 14;   // distance entre le centre du vaisseau et chaque missile

    Missile gauche;
    gauche.centre = { joueur.centre.x - decalage, joueur.centre.y };
    gauche.vitesse = { 0, -360 };
    gauche.rayon = 25;

    Missile droite = gauche;          // copie du premier, puis on change seulement la position
    droite.centre.x = joueur.centre.x + decalage;

    missiles.push_back(gauche);
    missiles.push_back(droite);
    phase = Phase::EnVol;
}

void Jeu::avancer(double secondes, int dx, int dy) {
    if (phase == Phase::Victoire || vagueCourante >= vagues.size()) return;

    // --- Joueur ---
    const double norme = std::hypot(dx, dy);
    if (norme > 0) {
        orientation = { dx / norme, dy / norme };
        joueur.centre.x = std::clamp(joueur.centre.x + orientation.x * 190 * secondes,
                                     zone.x + joueur.rayon, zone.x + zone.largeur - joueur.rayon);
        joueur.centre.y = std::clamp(joueur.centre.y + orientation.y * 190 * secondes,
                                     zone.y + joueur.rayon, zone.y + zone.hauteur - joueur.rayon);
    }

    // --- Apparition des ennemis de la vague en cours ---
    const std::vector<Apparition>& apparitions = vagues[vagueCourante].apparitions;
    tempsVague += secondes;
    while (prochaine < apparitions.size() && apparitions[prochaine].delai <= tempsVague) {
        const Apparition& a = apparitions[prochaine++];
        ennemis.push_back({ { a.position, rayonEnnemies }, a.vitesseY, a.pv, a.type, a.sprite});
        std::cout << a.sprite;
    }

    // --- Descente des ennemis ---
    for (Ennemi& e : ennemis) e.corps.centre.y += e.vitesseY * secondes;

    // --- Missiles : avance, sortie d'écran, collision avec les ennemis ---
    for (std::size_t i = 0; i < missiles.size(); ) {
        bool detruit = piste.avancer(missiles[i], secondes) == Contact::Sortie;
        for (Ennemi& e : ennemis) {
            if (detruit) break;
            const double distance = std::hypot(missiles[i].centre.x - e.corps.centre.x,
                                               missiles[i].centre.y - e.corps.centre.y);
            if (distance <= missiles[i].rayon + e.corps.rayon) {
                --e.pv;            // l'ennemi perd un point de vie
                detruit = true;    // le missile est consommé
            }
        }
        if (detruit) missiles.erase(missiles.begin() + i);
        else ++i;
    }

    // --- Retire les ennemis morts ou sortis par le bas ---
    ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(),
                                 [](const Ennemi& e) {
                                     return e.pv <= 0 || e.corps.centre.y - e.corps.rayon > hauteurEcran;
                                 }), ennemis.end());

    // --- Vague terminée : tout est apparu et plus aucun ennemi ---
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
    std::vector<Vague> sauvegarde = std::move(vagues);   // garde les vagues chargées
    *this = Jeu{};
    vagues = std::move(sauvegarde);
}