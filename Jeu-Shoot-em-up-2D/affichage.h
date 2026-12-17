#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>
#include <array>

constexpr float laargeur = 450;
constexpr float haauteur = 800;

// Un calque du fond : image, vitesse relative (petit = loin) et texture chargée
struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
};

// Images de l'interface (menu / pause)
struct Interface {
    SDL_Texture* fondMenu = nullptr;        // menu.png (image 450x800 avec le bouton play dessiné)
    SDL_Texture* iconePause = nullptr;      // pause.png
    SDL_Texture* boutonMenu = nullptr;      // bouton_menu.png
    SDL_Texture* boutonContinue = nullptr;  // bouton_continue.png
    SDL_Texture* iconeMusique = nullptr;    // musique-reiko.png (sprite sheet : son à gauche, coupé à droite)
};

struct Resultat {
    SDL_Texture* VICTORY = nullptr;        // VICTORY.png
    SDL_Texture* iconeGG = nullptr;        // GG.png
    SDL_Texture* LOSE = nullptr;           // LOSE.png
    SDL_Texture* iconeFF = nullptr;        // FF.png
};

// Zones cliquables ("carrés invisibles") : x, y, largeur, hauteur
inline constexpr SDL_FRect boutonPlay{ 152, 325, 147, 146 };  // sur le bouton play de menu.png
inline constexpr SDL_FRect boutonPause{ 400, 10, 40, 40 };    // icône pause en haut à droite
inline constexpr SDL_FRect boutonContinue{ 105, 330, 240, 80 };
inline constexpr SDL_FRect boutonRetourMenu{ 105, 430, 240, 80 };
inline constexpr SDL_FRect boutonMusique{ 10, 10, 40, 40 };   // icône musique en haut à gauche

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu,
    SDL_Texture* imageMissile, SDL_Texture* imageJoueur,
    const std::array<SDL_Texture*, nombreTypes>& imagesEnnemis,
    const std::array<Calque, 2>& plans,
    double camera, const Interface& ui, const Resultat& res,
    bool musiqueCoupee);