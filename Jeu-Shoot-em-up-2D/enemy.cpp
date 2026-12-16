#include "enemy.h"

void Enemy::avancer(double secondes) {
    corps.centre.y += vitesseY * secondes;
}

void Enemy::subirDegats(int degats) {
    pv -= degats;
}

bool Enemy::estSortiBas(double hauteurEcran) const {
    return corps.centre.y - corps.rayon > hauteurEcran;
}

float Enemy::coteSprite() const {
    return cotesSpritesEnnemis[static_cast<std::size_t>(type)];
}