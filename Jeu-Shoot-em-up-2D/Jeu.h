#pragma once
#include "piste.hpp"
#include "vagues.h"
#include <cstddef>
#include <vector>

enum class Phase { Pret, EnVol, Victoire, Defaite }; 
enum class Ecran { Menu, Jeu, Pause };

struct Jeu {
    static constexpr double largeurEcran = 450;
    static constexpr double hauteurEcran = 800;
    static constexpr double limiteHaut = 0;     // MODIF : le joueur peut monter jusqu'en haut
    static constexpr double limiteBas = 740;   // MODIF : ligne du HUD

    Hero joueur{ {{ 225, 670 }, 18 }, 10};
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
    bool joueurTouche = false;     // vrai tant que le joueur est en contact avec un ennemi

    void espace();
    void jouer();      // Menu -> nouvelle partie
    void pause();      // Jeu -> Pause
    void reprendre();  // Pause -> Jeu
    void menu();       // retour au menu (partie abandonnée, pas de sauvegarde)
    void recommencer();
    void avancer(double secondes, int dx, int dy);
};