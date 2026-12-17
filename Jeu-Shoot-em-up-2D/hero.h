#pragma once
#include "entity.h"
#include <vector>

class Hero : public Entity {
public:
    static constexpr double vitesse = 210.0;
    static constexpr int pvMax = 10;
    static constexpr double delaiTir = 0.18; // cadence indépendante des FPS

    int pv = pvMax;
    Point orientation{ 1, 0 };
    bool enContact = false;
    double tempsInvulnerable = 0.0;
    double tempsFlashDegats = 0.0;
    double cooldownTir = 0.0;

    Hero(Point centre = { 225, 670 }, double rayon = 18, int pointsDeVie = pvMax)
        : Entity(centre, rayon), pv(pointsDeVie) {}

    void mettreAJour(double secondes);
    void deplacer(double secondes, int dx, int dy,
                  double largeurEcran, double limiteHaut, double limiteBas);
    bool tirer(std::vector<Missile>& missiles);
    bool subirDegats(int degats = 1);
    bool mettreAJourContact(bool toucheMaintenant);

    bool estInvulnerable() const { return tempsInvulnerable > 0.0; }
    bool estMort() const { return pv <= 0; }
};