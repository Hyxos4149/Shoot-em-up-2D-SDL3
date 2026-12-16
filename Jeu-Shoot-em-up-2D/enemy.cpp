#include "enemy.h"
#include <algorithm>

void Enemy::avancer(double secondes) {
    // CHANGÉ : comportement différencié selon le type
    switch (type) {
    case TypeEnnemi::Asteroide:
        corps.centre.y += parametre * secondes;   // parametre = vitesse de descente (px/s)
        break;
    case TypeEnnemi::Planete:
        corps.centre.y += parametre * secondes;   // comportement actuel conservé
        break;
    case TypeEnnemi::Etoile:
        corps.centre.y += parametre * secondes;   // comportement actuel conservé
        break;
    case TypeEnnemi::TrouNoir:
        corps.centre.y += parametre * secondes;   // comportement actuel conservé
        break;
    }
}

void Enemy::subirDegats(int degats) {
    pv -= degats;
    if (pv <= 0 && type == TypeEnnemi::TrouNoir && !secondePhase) {
        secondePhase = true;
        sprite += 1;
        pv = std::max(1, pvInitiaux * 2);
    }
}

bool Enemy::estSortiBas(double hauteurEcran) const {
    return corps.centre.y - corps.rayon > hauteurEcran;
}

const ConfigEnnemi& Enemy::config() const {
    return configPourType(type);
}