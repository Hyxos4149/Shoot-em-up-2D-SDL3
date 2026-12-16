#pragma once
#include "entity.h"
#include <array>
#include <cstddef>

enum class TypeEnnemi { Asteroide, Planete, Etoile, TrouNoir };

inline constexpr std::size_t nombreTypes = 4;
inline constexpr double rayonEnnemies = 24.0;

// Côté (en pixels) d'une case de sprite pour chaque type (même ordre que TypeEnnemi)
inline constexpr std::array<float, nombreTypes> cotesSpritesEnnemis{
    33.0f, 64.0f, 32.0f, 488.0f
};

class Enemy : public Entity {
public:
    double vitesseY = 0;
    int pv = 1;
    TypeEnnemi type = TypeEnnemi::Asteroide;
    int sprite = 0;

    Enemy(Point position, double rayon, double vitesseY, int pv, TypeEnnemi type, int sprite)
        : Entity(position, rayon), vitesseY(vitesseY), pv(pv), type(type), sprite(sprite) {}

    void avancer(double secondes);
    void subirDegats(int degats = 1);
    bool estMort() const { return pv <= 0; }
    bool estSortiBas(double hauteurEcran) const;
    float coteSprite() const;
};