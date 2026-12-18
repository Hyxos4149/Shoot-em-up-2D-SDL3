#include "entity.h"
#include <cmath>

bool Entity::touche(const Entity& autre) const {
    const double distance = std::hypot(
        corps.centre.x - autre.corps.centre.x,
        corps.centre.y - autre.corps.centre.y
        );
    return distance <= corps.rayon + autre.corps.rayon;
}

bool Entity::horsEcran(double largeur, double hauteur) const {
    return corps.centre.x + corps.rayon < 0
           || corps.centre.x - corps.rayon > largeur
           || corps.centre.y + corps.rayon < 0
           || corps.centre.y - corps.rayon > hauteur;
}

void Missile::avancer(double secondes) {
    corps.centre.x += vitesse.x * secondes;
    corps.centre.y += vitesse.y * secondes;
}