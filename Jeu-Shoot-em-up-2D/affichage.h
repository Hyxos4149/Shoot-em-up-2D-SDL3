#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <array>

constexpr float laargeur = 450;
constexpr float haauteur = 800;

// Taille visuelle du sprite de missile joueur (en pixels)
constexpr float tailleMissileJoueur = 75.0f;

// Un calque du fond : image, vitesse relative (petit = loin) et texture chargée
struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
};

// Images de l'interface (menu / pause / musique)
struct Interface {
    SDL_Texture* fondMenu = nullptr;       // menu.png
    SDL_Texture* iconePause = nullptr;     // pause.png
    SDL_Texture* boutonMenu = nullptr;     // bouton_menu.png
    SDL_Texture* boutonContinue = nullptr; // bouton_continue.png
    SDL_Texture* iconeMusique = nullptr;   // music-ico.png (gauche = actif, droite = coupé)
};

struct Resultat {
    SDL_Texture* VICTORY = nullptr; // VICTORY.png
    SDL_Texture* iconeGG = nullptr; // GG.png
    SDL_Texture* LOSE = nullptr;    // LOSE.png
    SDL_Texture* iconeFF = nullptr; // FF.png
};

// Zones cliquables : x, y, largeur, hauteur
inline constexpr SDL_FRect boutonPlay{ 152, 325, 147, 146 };
inline constexpr SDL_FRect boutonPause{ 400, 10, 40, 40 };
inline constexpr SDL_FRect boutonContinue{ 105, 330, 240, 80 };
inline constexpr SDL_FRect boutonRetourMenu{ 105, 430, 240, 80 };
inline constexpr SDL_FRect boutonMusique{ 10, 10, 40, 40 };

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu,
              SDL_Texture* imageMissile, SDL_Texture* imageJoueur,
              const std::array<SDL_Texture*, nombreTypes>& imagesEnnemis,
              SDL_Texture* imageMissileEnnemi, SDL_Texture* imageMissileBoss,
              const std::array<Calque, 2>& plans,
              double camera, const Interface& ui, const Resultat& res,
              double msRendu, bool musiqueCoupee);