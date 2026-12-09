#include "affichage.hpp"
#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* nom) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + nom;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;


    if (!SDL_CreateWindowAndRenderer("La city des Stars", 800, 670, 0, &fenetre, &rendu)) {
        SDL_Log("Creation : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imagePalet = chargerImage(rendu, "bullet.png");
    if (!imagePalet) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }
    SDL_Texture* imageBalises = chargerImage(rendu, "CelestialObjects.png");
    if (!imageBalises) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    Jeu jeu;
    bool clicArme = false;
    constexpr double pas = 1.0 / 120.0;
    double reserve = 0;
    Uint64 precedent = SDL_GetTicksNS();
    bool actif = true;
    int sortie = 0;
    while (actif) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) actif = false;
            if (e.type == SDL_EVENT_WINDOW_FOCUS_LOST) clicArme = false;
            if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP)
                && e.button.button == SDL_BUTTON_LEFT) {
                if (!SDL_ConvertEventToRenderCoordinates(rendu, &e)) {
                    clicArme = false;
                    continue;
                }
                const SDL_FPoint point{ e.button.x, e.button.y };
                const bool dedans = SDL_PointInRectFloat(&point, &boutonRappel);
                if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                    clicArme = dedans;
                }
                else {
                    if (clicArme && dedans) jeu.rappeler();
                    clicArme = false;
                }
            }
            if (e.type != SDL_EVENT_KEY_DOWN || e.key.repeat) continue;
            switch (e.key.scancode) {
            case SDL_SCANCODE_ESCAPE: actif = false; break;
            case SDL_SCANCODE_SPACE: jeu.espace(); break;
            case SDL_SCANCODE_R: jeu.rappeler(); break;
            case SDL_SCANCODE_SEMICOLON: jeu.piste.changerMateriau(); break;
            default: break;
            }
        }
        if (!actif) break;
        const Uint64 maintenant = SDL_GetTicksNS();
        reserve += std::min((maintenant - precedent) / 1.0e9, 0.1);
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        while (reserve >= pas) {
            jeu.avancer(pas, dx, dy);
            reserve -= pas;
        }
        if (!dessiner(rendu, jeu, imagePalet, imageBalises)) {
            SDL_Log("Affichage : %s", SDL_GetError());
            sortie = 1;
            break;
        }
        SDL_Delay(8);
    }
    SDL_DestroyTexture(imagePalet);
    SDL_DestroyTexture(imageBalises);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return sortie;
}
