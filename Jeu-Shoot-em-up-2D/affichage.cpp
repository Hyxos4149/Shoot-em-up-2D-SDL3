#include "affichage.h"
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>
#include <algorithm>

namespace {
    SDL_FRect rectangleCentre(Point centre, double rayon) {
        return { static_cast<float>(centre.x - rayon), static_cast<float>(centre.y - rayon),
                static_cast<float>(2 * rayon), static_cast<float>(2 * rayon) };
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

bool dessiner(SDL_Renderer* r, const Jeu& jeu, SDL_Texture* imageMissile,
    SDL_Texture* imageJoueur, SDL_Texture* imageBalises) {
    const bool victoire = jeu.phase == Phase::Victoire;
    if (!SDL_SetRenderDrawColor(r, 18, victoire ? 80 : 30, 48, 255)
        || !SDL_RenderClear(r)) return false;

    // Zone joueur EN BAS (450x800)
    const SDL_FRect zone{ float(Jeu::zone.x), float(Jeu::zone.y),
                         float(Jeu::zone.largeur), float(Jeu::zone.hauteur) };
    if (!SDL_SetRenderDrawColor(r, 33, 54, 80, 255) || !SDL_RenderFillRect(r, &zone)
        || !SDL_SetRenderDrawColor(r, 105, 163, 230, 255) || !SDL_RenderRect(r, &zone)
        || !SDL_RenderDebugText(r, zone.x + 8, zone.y + 8, "ZONE JOUEUR")) return false;

    // Joueur = chara.png (cercle bleu en secours)
    if (imageJoueur) {
        const SDL_FRect dest = rectangleCentre(jeu.joueur.centre, jeu.joueur.rayon);
        if (!SDL_RenderTexture(r, imageJoueur, nullptr, &dest)) return false;
    }
    else if (!SDL_SetRenderDrawColor(r, 120, 180, 255, 255)
        || !disque(r, jeu.joueur.centre, static_cast<int>(jeu.joueur.rayon))) return false;

    // Ennemis : première case de la planche si disponible, sinon disque rouge
    for (const Ennemi& e : jeu.ennemis) {
        if (imageBalises) {
            const SDL_FRect source{ 0, 0, 64, 64 };
            const SDL_FRect destination = rectangleCentre(e.corps.centre, e.corps.rayon);
            if (!SDL_RenderTexture(r, imageBalises, &source, &destination)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 220, 70, 70, 255)
                 || !disque(r, e.corps.centre, static_cast<int>(e.corps.rayon))) return false;
    }
    // Missile = bullet.png + ligne de visee
    // Missiles : texture si disponible, sinon disque orange
    for (const Missile& m : jeu.missiles) {
        if (imageMissile) {
            const SDL_FRect destination = rectangleCentre(m.centre, m.rayon);
            if (!SDL_RenderTexture(r, imageMissile, nullptr, &destination)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 255, 180, 65, 255)
                 || !disque(r, m.centre, static_cast<int>(m.rayon))) return false;
    }

    // HUD simplifie en bas
    const std::string info = "Vague : "
                             + std::to_string(std::min(jeu.vagueCourante + 1, jeu.vagues.size()))
                             + "/" + std::to_string(jeu.vagues.size());
    const char* aide = victoire ? "Victoire ! Espace : nouvelle partie"
        : "Fleches : bouger  Espace : frapper  R : rappel";
    if (!SDL_SetRenderDrawColor(r, 31, 44, 64, 255)
        || !SDL_RenderLine(r, 0, 740, 449, 740)) return false;
    return SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
        && SDL_RenderDebugText(r, 12, 748, info.c_str())
        && SDL_RenderDebugText(r, 12, 770, aide)
        && SDL_RenderPresent(r);
}