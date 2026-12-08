#pragma once
#include "jeu.hpp"
#include <SDL3/SDL.h>
bool dessiner(SDL_Renderer* rendu, const Jeu& jeu, SDL_Texture* image, SDL_Texture* imageBalises);

inline constexpr SDL_FRect boutonRappel{ 612, 617, 172, 36 };
