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

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, SDL_Texture* imageMissile,
              SDL_Texture* imageJoueur, SDL_Texture* imagePlanetes,
              const std::array<Calque, 2>& plans, double camera);