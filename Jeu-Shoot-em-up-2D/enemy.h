#pragma once
#include "entity.h"
#include <array>
#include <cstddef>
#include <vector>

enum class TypeEnnemi { Asteroide, Planete, Etoile, TrouNoir };

inline constexpr std::size_t nombreTypes = 4;

struct ConfigEnnemi {
    double rayon;          // rayon de la hitbox de l'ennemi
    float largeurCase;     // largeur d'une case de la planche en pixels
    float hauteurCase;     // hauteur d'une case (0 = toute la hauteur)
    double vitesseY;       // vitesse de descente (px/s)
    int points;            // score à la destruction
    double cadenceTir;     // secondes entre deux tirs (0 = ne tire pas)
    double vitesseMissile; // vitesse des missiles tirés droit devant (px/s)
    double rayonMissile;   // hitbox des missiles tirés
};

// Même ordre que TypeEnnemi : Asteroide, Planete, Etoile, TrouNoir
inline constexpr std::array<ConfigEnnemi, nombreTypes> configsEnnemis{ {
    { 22.0,  33.0f, 33.0f, 120.0,  100, 0.0,   0.0, 0.0 }, // Asteroide : ligne droite, ne tire pas
    { 24.0,  64.0f, 64.0f,  45.0,  200, 2.0, 260.0, 7.0 }, // Planete   : tire droit devant
    { 22.0,  32.0f, 32.0f,  85.0,  150, 0.0,   0.0, 0.0 }, // Etoile    : oscille (mettez > 0 pour tirer)
    { 34.0, 488.0f,  0.0f,  70.0, 1000, 2.0, 230.0, 8.0 }, // TrouNoir  : boss 2 phases, tirs droits
} };

inline constexpr const ConfigEnnemi& configPourType(TypeEnnemi type) {
    return configsEnnemis[static_cast<std::size_t>(type)];
}

inline const char* nomType(TypeEnnemi type) {
    switch (type) {
    case TypeEnnemi::Asteroide: return "asteroide";
    case TypeEnnemi::Planete:   return "planete";
    case TypeEnnemi::Etoile:    return "etoile";
    case TypeEnnemi::TrouNoir:  return "trounoir";
    }
    return "inconnu";
}

class Enemy : public Entity {
public:
    double xInitial = 0;
    double tempsVie = 0;
    double phaseOscillation = 0.0;
    double cooldownTir = 1.4;
    double tempsCharge = 0; // > 0 juste avant un tir (indice visuel)
    double tempsFlash = 0;  // > 0 juste après un coup reçu
    int pv = 1;
    int pvInitiaux = 1;
    bool secondePhase = false;
    TypeEnnemi type = TypeEnnemi::Asteroide;
    int sprite = 0;

    Enemy(Point position, int pv, TypeEnnemi type, int sprite)
        : Entity(position, configPourType(type).rayon),
        xInitial(position.x),
        cooldownTir(type == TypeEnnemi::TrouNoir ? 1.8 : 1.2),
        pv(pv),
        pvInitiaux(pv),
        type(type),
        sprite(sprite) {}

    void avancer(double secondes, double largeurEcran);
    bool mettreAJourTir(double secondes, std::vector<Missile>& missilesEnnemis);
    void subirDegats(int degats = 1);
    bool estMort() const { return pv <= 0; }
    bool estSortiBas(double hauteurEcran) const;
    const ConfigEnnemi& config() const;
};