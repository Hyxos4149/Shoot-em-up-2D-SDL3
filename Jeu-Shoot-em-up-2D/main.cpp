#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <cmath>

int main(int, char**)
{
    constexpr int largeur = 800;
    constexpr int hauteur = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Decouverte SDL", largeur, hauteur,
        0, &fenetre, &rendu)) {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_FRect carre{ 368.0f, 268.0f, 64.0f, 64.0f };
    constexpr float vitesse = 240.0f; // pixels par seconde
    Uint64 precedent = SDL_GetTicksNS();

    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
        precedent = maintenant;

        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        const float longueur = std::sqrt(dx * dx + dy * dy);
        if (longueur > 0.0f) {
            carre.x += dx / longueur * vitesse * dt;
            carre.y += dy / longueur * vitesse * dt;
        }
        carre.x = std::clamp(carre.x, 0.0f, largeur - carre.w);
        carre.y = std::clamp(carre.y, 0.0f, hauteur - carre.h);

        SDL_SetRenderDrawColor(rendu, 20, 30, 48, 255);
        SDL_RenderClear(rendu);
        SDL_SetRenderDrawColor(rendu, 255, 180, 65, 255);
        SDL_RenderFillRect(rendu, &carre);
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}