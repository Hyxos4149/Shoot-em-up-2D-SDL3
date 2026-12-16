#pragma once
#include "entity.h"
#include <vector>

class Hero : public Entity {
public:
    static constexpr double vitesse = 190.0;

    int pv = 10;
    Point orientation{ 1, 0 };
    bool enContact = false; // vrai tant que le joueur touche un ennemi

    Hero(Point centre = { 225, 670 }, double rayon = 18, int pointsDeVie = 10)
        : Entity(centre, rayon), pv(pointsDeVie) {}

    void deplacer(double secondes, int dx, int dy,
                  double largeurEcran, double limiteHaut, double limiteBas);
    void tirer(std::vector<Missile>& missiles) const;
    void mettreAJourContact(bool toucheMaintenant);
    bool estMort() const { return pv <= 0; }
};