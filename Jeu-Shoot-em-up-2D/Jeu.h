#pragma once
#include "enemy.h"
#include "entity.h"
#include "hero.h"
#include "vagues.h"
#include <cstddef>
#include <string>
#include <vector>

enum class Phase { Pret, EnVol, Victoire, Defaite };
enum class Ecran { Menu, Jeu, Pause };

struct EvenementsAudio {
    bool tir = false;
    bool tirEnnemi = false;
    bool impact = false;
    bool destruction = false;
    bool degatJoueur = false;
};

struct Jeu {
    static constexpr double largeurEcran = 450;
    static constexpr double hauteurEcran = 800;
    static constexpr double limiteHaut = 0;
    static constexpr double limiteBas = 740; // ligne du HUD
    static constexpr double vitesseDefilement = 150.0; // px/s pour le parallaxe

    Hero joueur{};
    std::vector<Missile> missiles;
    std::vector<Missile> missilesEnnemis;
    std::vector<Vague> vagues;
    std::vector<Enemy> ennemis;

    std::size_t vagueCourante = 0;
    std::size_t prochaine = 0;
    double tempsVague = 0.0;
    Phase phase = Phase::Pret;
    Ecran ecran = Ecran::Menu;

    int score = 0;
    bool afficherCommandes = false;
    bool modeDebug = false;
    std::string erreurChargement;
    EvenementsAudio audio{};

    void jouer();
    void pause();
    void reprendre();
    void menu();
    void recommencer();
    void tirer();
    void espace();
    void avancer(double secondes, int dx, int dy, bool tirContinu);

    bool estEnFinDePartie() const {
        return ecran == Ecran::Jeu && (phase == Phase::Victoire || phase == Phase::Defaite);
    }
    double vitesseDefilementCourante() const { return vitesseDefilement; }
    const Enemy* bossActif() const;
};