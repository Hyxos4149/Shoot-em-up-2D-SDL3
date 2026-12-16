#include "hero.h"
#include <algorithm>
#include <cmath>

void Hero::deplacer(double secondes, int dx, int dy,
                    double largeurEcran, double limiteHaut, double limiteBas) {
    const double norme = std::hypot(dx, dy);
    if (norme <= 0) return;

    orientation = { dx / norme, dy / norme };
    corps.centre.x = std::clamp(
        corps.centre.x + orientation.x * vitesse * secondes,
        corps.rayon, largeurEcran - corps.rayon
        );
    corps.centre.y = std::clamp(
        corps.centre.y + orientation.y * vitesse * secondes,
        limiteHaut + corps.rayon, limiteBas - corps.rayon
        );
}

void Hero::tirer(std::vector<Missile>& missiles) const {
    constexpr double decalage = 14.0;
    constexpr Point vitesseMissile{ 0, -360 };
    constexpr double rayonMissile = 25.0;

    missiles.emplace_back(
        Point{ corps.centre.x - decalage, corps.centre.y }, vitesseMissile, rayonMissile
        );
    missiles.emplace_back(
        Point{ corps.centre.x + decalage, corps.centre.y }, vitesseMissile, rayonMissile
        );
}

void Hero::mettreAJourContact(bool toucheMaintenant) {
    if (toucheMaintenant && !enContact) {
        --pv; // un seul dégât à l'entrée en contact
    }
    enContact = toucheMaintenant;
}