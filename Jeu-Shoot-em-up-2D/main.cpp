#include "Jeu.h"
#include "affichage.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include "vagues.h"
#include <array>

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

    // Fenetre verticale style jeu mobile (portrait 450x800)
    if (!SDL_CreateWindowAndRenderer("La city des Stars", 450, 800, 0, &fenetre, &rendu)) {
        SDL_Log("Creation : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Jeu jeu;
    const char* base = SDL_GetBasePath();
    std::string erreur;
    if (!base || !chargerVagues(std::string(base) + "assets/vagues/", jeu.vagues, erreur)) {
        SDL_Log("Vagues : %s", erreur.c_str());
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* imageMissile = chargerImage(rendu, "bullet.png");
    SDL_Texture* imageJoueur = chargerImage(rendu, "chara.png");
    SDL_Texture* imageBalises = chargerImage(rendu, "CelestialObjects.png");

    std::array<Calque, 2> plans{{
        { "twinkle_space_black.png", 0.25 },
        { "parallaxe_galaxie.png", 0.60 },
       // { "miasma_abstract_purple_reverse.png", 0.25 }
    }};
    for (Calque& plan : plans) plan.texture = chargerImage(rendu, plan.fichier);
    double camera = 0;

    constexpr double pas = 1.0 / 120.0;
    double reserve = 0;
    Uint64 precedent = SDL_GetTicksNS();
    bool actif = true;
    int sortie = 0;
    while (actif) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) actif = false;
            if (e.type != SDL_EVENT_KEY_DOWN || e.key.repeat) continue;
            switch (e.key.scancode) {
            case SDL_SCANCODE_ESCAPE: actif = false; break;
            case SDL_SCANCODE_SPACE: jeu.espace(); break;
            case SDL_SCANCODE_R: jeu.rappeler(); break;
            default: break;
            }
        }
        if (!actif) break;
        const Uint64 maintenant = SDL_GetTicksNS();
        const double ecoule = std::min((maintenant - precedent) / 1.0e9, 0.1);
        reserve += ecoule;
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        camera += 200.0 * ecoule;          // défilement continu, indépendant du joueur
        while (reserve >= pas) {
            jeu.avancer(pas, dx, dy);
            reserve -= pas;
        }
        if (!dessiner(rendu, jeu, imageMissile, imageJoueur, imageBalises, plans, camera)) {
            SDL_Log("Affichage : %s", SDL_GetError());
            sortie = 1;
            break;
        }
        SDL_Delay(8);
    }
    SDL_DestroyTexture(imageMissile);
    SDL_DestroyTexture(imageJoueur);
    SDL_DestroyTexture(imageBalises);
    for (Calque& plan : plans) SDL_DestroyTexture(plan.texture);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return sortie;
}