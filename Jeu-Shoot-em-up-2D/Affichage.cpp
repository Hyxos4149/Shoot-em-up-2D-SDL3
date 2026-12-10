#include "affichage.h"
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>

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

bool dessiner(SDL_Renderer* r, const Jeu& jeu, SDL_Texture* imagePalet,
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

    // planete 
        if (imageBalises && !victoire) {
        const Disque& cible = jeu.balises[jeu.prises];
        constexpr float cote = 64.0f;
        const SDL_FRect source{ static_cast<float>(jeu.prises) * cote, 0, cote, cote };
        const SDL_FRect destination = rectangleCentre(cible.centre, cible.rayon);
        if (!SDL_RenderTexture(r, imageBalises, &source, &destination)) return false;
    }

    // Palet = bullet.png + ligne de visee
    const Point pos = jeu.palet.centre;
    if (!SDL_SetRenderDrawColor(r, 255, 180, 65, 255)) return false;
    const Point direction = jeu.directionFrappe();
    if (jeu.aPortee() &&
        !SDL_RenderLine(r, float(pos.x), float(pos.y),
            float(pos.x + 65 * direction.x), float(pos.y + 65 * direction.y))) return false;
    if (imagePalet) {
        const SDL_FRect destination = rectangleCentre(pos, jeu.palet.rayon);
        if (!SDL_RenderTexture(r, imagePalet, nullptr, &destination)) return false;
    }
    else if (!disque(r, pos, static_cast<int>(jeu.palet.rayon))) return false;

    // HUD simplifie en bas
    const std::string info = "Planet : " + std::to_string(jeu.prises) + "/4";
    const char* aide = victoire ? "Victoire ! Espace : nouvelle partie"
        : "Fleches : bouger  Espace : frapper  R : rappel";
    if (!SDL_SetRenderDrawColor(r, 31, 44, 64, 255)
        || !SDL_RenderLine(r, 0, 740, 449, 740)) return false;
    return SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
        && SDL_RenderDebugText(r, 12, 748, info.c_str())
        && SDL_RenderDebugText(r, 12, 770, aide)
        && SDL_RenderPresent(r);
}