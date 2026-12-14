#pragma once
#include "piste.hpp"
#include "vagues.h"
#include <cstddef>
#include <vector>

enum class Phase { Pret, EnVol, Victoire };
enum class Ecran { Menu, Jeu, Pause };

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
    std::vector<Vague> vagues;     // rempli par le parser (main.cpp)
    std::vector<Ennemi> ennemis;   // ennemis actuellement à l'écran
    std::size_t vagueCourante = 0;
    std::size_t prochaine = 0;
    double tempsVague = 0;
    Phase phase = Phase::Pret;
    Ecran ecran = Ecran::Menu;     // on démarre sur le menu

    void espace();
    void jouer();      // Menu -> nouvelle partie
    void pause();      // Jeu -> Pause
    void reprendre();  // Pause -> Jeu
    void menu();       // retour au menu (partie abandonnée, pas de sauvegarde)
    void recommencer();
    void avancer(double secondes, int dx, int dy);
};