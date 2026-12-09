#include "affichage.hpp"
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>

namespace {
    SDL_FRect rectangleCentre(Point centre, double rayon) {
        return { static_cast<float>(centre.x - rayon), static_cast<float>(centre.y - rayon),
                static_cast<float>(2 * rayon), static_cast<float>(2 * rayon) };
    }

    // Une seule lecture du PNG par renderer. SDL libère ses textures avec le renderer.
    SDL_Texture* obtenirPlanche(SDL_Renderer* rendu) {
        const SDL_PropertiesID proprietes = SDL_GetRendererProperties(rendu);
        if (!proprietes) return nullptr;
        constexpr const char* cle = "La city des Stars.planche";
        auto* texture = static_cast<SDL_Texture*>(SDL_GetPointerProperty(proprietes, cle, nullptr));
        if (texture) return texture;

        const char* dossier = SDL_GetBasePath();
        if (!dossier) return nullptr;
        const std::string chemin = std::string(dossier) + "assets/CelestialObjects.png";
        texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return nullptr;
        }
        if (!SDL_SetPointerProperty(proprietes, cle, texture)) {
            SDL_DestroyTexture(texture);
            return nullptr;
        }
        return texture;
    }

    bool disque(SDL_Renderer* r, Point centre, int rayon) {
        const float x = static_cast<float>(centre.x);
        const float y = static_cast<float>(centre.y);
        for (int dy = -rayon; dy <= rayon; ++dy) {
            const float dx = std::sqrt(static_cast<float>(rayon * rayon - dy * dy));
            if (!SDL_RenderLine(r, x - dx, y + dy, x + dx, y + dy)) return false;
        }
        return true;
    }
}

bool dessiner(SDL_Renderer* r, const Jeu& jeu, SDL_Texture* imagePalet, SDL_Texture* imageBalises) {
    const bool victoire = jeu.phase == Phase::Victoire;
    if (!SDL_SetRenderDrawColor(r, 18, victoire ? 80 : 30, 48, 255)
        || !SDL_RenderClear(r)) return false;
    const SDL_FRect zone{ float(Jeu::zone.x), float(Jeu::zone.y),
                         float(Jeu::zone.largeur), float(Jeu::zone.hauteur) };
    if (!SDL_SetRenderDrawColor(r, 33, 54, 80, 255) || !SDL_RenderFillRect(r, &zone)
        || !SDL_SetRenderDrawColor(r, 105, 163, 230, 255) || !SDL_RenderRect(r, &zone)
        || !SDL_RenderDebugText(r, zone.x + 8, zone.y + 8, "ZONE JOUEUR")
        || !disque(r, jeu.joueur.centre, static_cast<int>(jeu.joueur.rayon))) return false;
    if (!victoire) {
        const Disque& cible = jeu.balises[jeu.prises];
        // La planche contient quatre motifs de 32 × 32, de gauche à droite.
        constexpr float cote = 32.0f;
        const SDL_FRect source{ static_cast<float>(jeu.prises) * cote, 0, cote, cote };
        const SDL_FRect destination = rectangleCentre(cible.centre, cible.rayon);
        if (!SDL_RenderTexture(r, imageBalises, &source, &destination)) return false;
    }

    const Point pos = jeu.palet.centre;
    if (!SDL_SetRenderDrawColor(r, 255, 180, 65, 255)) return false;
    const Point direction = jeu.directionFrappe();
    if (jeu.aPortee() &&
        !SDL_RenderLine(r, static_cast<float>(pos.x), static_cast<float>(pos.y),
            static_cast<float>(pos.x + 65 * direction.x),
            static_cast<float>(pos.y + 65 * direction.y))) return false;
    if (imagePalet) {
        const SDL_FRect destination = rectangleCentre(pos, jeu.palet.rayon);
        if (!SDL_RenderTexture(r, imagePalet, nullptr, &destination)) return false;
    }
    else if (!disque(r, pos, static_cast<int>(jeu.palet.rayon))) {
        return false;
    }

    const std::string info = "Balises : " + std::to_string(jeu.prises)
        + "/4    Mur droit : " + jeu.piste.nomMurDroit();
    const char* aide = victoire ? "Victoire ! Espace : nouvelle partie"
        : "Fleches : bouger  Espace : frapper  R : rappel  M : mur";
    if (!SDL_SetRenderDrawColor(r, 31, 44, 64, 255)
        || !SDL_RenderLine(r, 0, 600, 799, 600)
        || !SDL_SetRenderDrawColor(r, victoire ? 44 : 61, 82, 105, 255)
        || !SDL_RenderFillRect(r, &boutonRappel)) return false;
    return SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
        && SDL_RenderDebugText(r, 16, 615, info.c_str())
        && SDL_RenderDebugText(r, 16, 638, aide)
        && SDL_RenderDebugText(r, boutonRappel.x + 24, boutonRappel.y + 14, "Rappeler le bullet")
        && SDL_RenderPresent(r);
}

bool dessiner(SDL_Renderer* r, const Jeu& jeu, SDL_Texture* imagePalet) {
    SDL_Texture* planche = obtenirPlanche(r);
    return planche && dessiner(r, jeu, imagePalet, planche);
}

bool dessiner(SDL_Renderer* r, const Jeu& jeu) {
    return dessiner(r, jeu, nullptr);
}