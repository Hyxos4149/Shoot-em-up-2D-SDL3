#pragma once
#include "piste.hpp"
#include "vagues.h"
#include <cstddef>
#include <vector>

enum class Phase { Pret, EnVol, Victoire };

struct Zone {
    double x, y, largeur, hauteur;
};

struct Jeu {
    static constexpr Zone zone{ 10, 580, 430, 180 };
    static constexpr double hauteurEcran = 800;
    Disque joueur{ { 225, 670 }, 18 };
    Point orientation{ 1, 0 };
    Piste piste{ 450, 800 };
    std::vector<Missile> missiles;
    std::vector<Vague> vagues;           // rempli par le parser (main.cpp)
    std::vector<Ennemi> ennemis;         // ennemis actuellement à l'écran
    std::size_t vagueCourante = 0;
    std::size_t prochaine = 0;           // index de la prochaine apparition de la vague
    double tempsVague = 0;               // temps écoulé depuis le début de la vague
    Phase phase = Phase::Pret;
    void espace();
    void rappeler();
    void recommencer();
    void avancer(double secondes, int dx, int dy);
};