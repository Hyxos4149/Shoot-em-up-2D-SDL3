#pragma once
#include "Jeu.h"
#include <SDL3/SDL.h>

bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, SDL_Texture* imageMissile,
    SDL_Texture* imageJoueur, SDL_Texture* imageBalises);