#pragma once
#include "piste.hpp"
#include <array>
#include <cstddef>

enum class Phase { Pret, EnVol, Victoire };

struct Zone { double x, y, largeur, hauteur; };
    double x, y, largeur, hauteur;
};

struct Jeu {
    static constexpr Zone zone{ 10, 580, 430, 180 };
    static constexpr Point remise{ 225, 670 };
    Disque joueur{ { 225, 670 }, 18 };
    Point orientation{ 1, 0 };
    Piste piste{ 450, 800 };
    Palet palet{ remise,{ 0, 0 }, 10 };
    std::array<Disque, 4> balises{ {
        { { 110, 120 }, 16 },{ { 340, 90 }, 16 },{ { 330, 320 }, 16 },{ { 120, 400 }, 16 }
    } };
    std::size_t prises = 0;
    Phase phase = Phase::Pret;
    bool aPortee() const;
    Point directionFrappe() const;
    void espace();
    void rappeler();
    void avancer(double secondes, int dx, int dy);
};
