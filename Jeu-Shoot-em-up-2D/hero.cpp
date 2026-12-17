#include "hero.h"
#include <algorithm>
#include <cmath>

void Hero::mettreAJour(double secondes) {
    tempsInvulnerable = std::max(0.0, tempsInvulnerable - secondes);
    tempsFlashDegats = std::max(0.0, tempsFlashDegats - secondes);
    cooldownTir = std::max(0.0, cooldownTir - secondes);
}

void Hero::deplacer(double secondes, int dx, int dy,
                    double largeurEcran, double limiteHaut, double limiteBas) {
    const double norme = std::hypot(dx, dy);
    if (norme <= 0.0) return;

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

bool Hero::tirer(std::vector<Missile>& missiles) {
    if (cooldownTir > 0.0) return false;

    constexpr double decalage = 18.0; // ajuster si besoin selon les canons de chara.png
    constexpr Point vitesseMissile{ 0, -440 };
    constexpr double rayonHitboxMissile = 8.0;

    missiles.emplace_back(
        Point{ corps.centre.x - decalage, corps.centre.y - 10.0 },
        vitesseMissile, rayonHitboxMissile
        );
    missiles.emplace_back(
        Point{ corps.centre.x + decalage, corps.centre.y - 10.0 },
        vitesseMissile, rayonHitboxMissile
        );

    cooldownTir = delaiTir;
    return true;
}

bool Hero::subirDegats(int degats) {
    if (tempsInvulnerable > 0.0 || pv <= 0) return false;
    pv = std::max(0, pv - degats);
    tempsInvulnerable = 1.2;
    tempsFlashDegats = 0.25;
    return true;
}

bool Hero::mettreAJourContact(bool toucheMaintenant) {
    bool degatRecu = false;
    if (toucheMaintenant) {
        degatRecu = subirDegats(1);
    }
    enContact = toucheMaintenant;
    return degatRecu;
}