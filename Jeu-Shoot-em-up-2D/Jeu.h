#pragma once
#include "enemy.h"
#include "entity.h"
#include "hero.h"
#include "vagues.h"
#include <cstddef>
#include <vector>

enum class Phase { Pret, EnVol, Victoire, Defaite };
enum class Ecran { Menu, Jeu, Pause };

struct Jeu {
    static constexpr double largeurEcran = 450;
    static constexpr double hauteurEcran = 800;
    static constexpr double limiteHaut = 0;
    static constexpr double limiteBas = 740; // ligne du HUD

    Hero joueur{};
    std::vector<Missile> missiles;
    std::vector<Vague> vagues;
    std::vector<Enemy> ennemis;

    std::size_t vagueCourante = 0;
    std::size_t prochaine = 0;
    double tempsVague = 0;
    Phase phase = Phase::Pret;
    Ecran ecran = Ecran::Menu;

    int score = 0;

    void espace();
    void jouer();
    void pause();
    void reprendre();
    void menu();
    void recommencer();
    void avancer(double secondes, int dx, int dy);
};