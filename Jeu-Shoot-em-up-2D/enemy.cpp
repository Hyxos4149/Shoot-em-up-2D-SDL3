#include "enemy.h"
#include <algorithm>

void Enemy::avancer(double secondes) {
    corps.centre.y += vitesseY * secondes;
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