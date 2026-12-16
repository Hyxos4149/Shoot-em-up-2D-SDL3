#pragma once
#include "entity.h"
#include <array>
#include <cstddef>

enum class TypeEnnemi { Asteroide, Planete, Etoile, TrouNoir };

inline constexpr std::size_t nombreTypes = 4;

struct ConfigEnnemi {
    double rayon;        // rayon de la hitbox (sert aussi de base à la taille affichée)
    float largeurCase;   // largeur d'une case de la planche en pixels
    float hauteurCase;   // hauteur d'une case en pixels (0 = toute la hauteur de la planche)
};

// Même ordre que l'enum TypeEnnemi : Asteroide, Planete, Etoile, TrouNoir
inline constexpr std::array<ConfigEnnemi, nombreTypes> configsEnnemis{ {
    { 24.0, 33.0f, 33.0f },   // Asteroide
    { 24.0, 64.0f, 64.0f },   // Planete
    { 24.0, 32.0f, 32.0f },   // Etoile
    { 32.0, 488.0f, 0.0f },   // TrouNoir : un peu plus grand, hauteur auto sur 1 ligne
} };

inline constexpr const ConfigEnnemi& configPourType(TypeEnnemi type) {
    return configsEnnemis[static_cast<std::size_t>(type)];
}

class Enemy : public Entity {
public:
    double parametre = 0;   // CHANGÉ (était vitesseY)
    int pv = 1;
    int pvInitiaux = 1;
    bool secondePhase = false;
    TypeEnnemi type = TypeEnnemi::Asteroide;
    int sprite = 0;

    Enemy(Point position, double parametre, int pv, TypeEnnemi type, int sprite)   // CHANGÉ
        : Entity(position, configPourType(type).rayon),
        parametre(parametre),   // CHANGÉ
        pv(pv), pvInitiaux(pv), type(type), sprite(sprite) {}

    void avancer(double secondes);
    void subirDegats(int degats = 1);
    bool estMort() const { return pv <= 0; }
    bool estSortiBas(double hauteurEcran) const;
    const ConfigEnnemi& config() const;
};