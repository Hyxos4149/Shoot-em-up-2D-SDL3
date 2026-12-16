#include "affichage.h"
#include <algorithm>
#include <cmath>
#include <string>

namespace {

    // Rectangle centré sur le corps qui préserve le ratio largeur/hauteur du sprite
    SDL_FRect rectangleProportionnel(Point centre, double rayon, float largeurSource, float hauteurSource) {
        const float base = static_cast<float>(3.0 * rayon);
        const float ratio = (hauteurSource > 0.0f) ? (largeurSource / hauteurSource) : 1.0f;
        float w = base;
        float h = base;
        if (ratio >= 1.0f) {
            w = base * ratio;
        }
        else {
            h = base / ratio;
        }
        return {
            static_cast<float>(centre.x) - w / 2.0f,
            static_cast<float>(centre.y) - h / 2.0f,
            w, h
        };
    }

    SDL_FRect rectangleCentre(Point centre, double rayon) {
        return { static_cast<float>(centre.x - rayon), static_cast<float>(centre.y - rayon),
                static_cast<float>(3 * rayon), static_cast<float>(3 * rayon) };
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

    bool texteCentre(SDL_Renderer* r, float y, const std::string& texte) {
        const float x = (laargeur - 8.0f * static_cast<float>(texte.size())) / 2.0f;
        return SDL_RenderDebugText(r, x, y, texte.c_str());
    }

    bool bouton(SDL_Renderer* r, SDL_Texture* image, const SDL_FRect& zone, const char* secours) {
        if (image) return SDL_RenderTexture(r, image, nullptr, &zone);
        return SDL_SetRenderDrawColor(r, 40, 40, 40, 255) && SDL_RenderFillRect(r, &zone)
            && SDL_SetRenderDrawColor(r, 220, 220, 220, 255) && SDL_RenderRect(r, &zone)
            && SDL_RenderDebugText(r, zone.x + 8, zone.y + zone.h / 2 - 4, secours);
    }

    bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double camera) {
        if (!plan.texture) return true;
        const double decalage = std::fmod(camera * plan.facteur, haauteur);
        SDL_FRect destination{ 0, static_cast<float>(decalage), laargeur, haauteur };
        if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
        destination.y -= haauteur;
        return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
    }

    bool dessinerMenu(SDL_Renderer* r, const Interface& ui) {
        if (!SDL_SetRenderDrawColor(r, 5, 5, 25, 255) || !SDL_RenderClear(r)) return false;
        if (ui.fondMenu) {
            const SDL_FRect plein{ 0, 0, laargeur, haauteur };
            if (!SDL_RenderTexture(r, ui.fondMenu, nullptr, &plein)) return false;
        }
        else if (!bouton(r, nullptr, boutonPlay, "PLAY")) {
            return false;
        }
        return SDL_SetRenderDrawColor(r, 230, 230, 230, 255)
            && texteCentre(r, 740, "Clic / Espace / Entree : jouer")
            && texteCentre(r, 760, "Echap : quitter")
            && SDL_RenderPresent(r);
    }

    bool dessinerFin(SDL_Renderer* r, SDL_Texture* fond, SDL_Texture* bandeau,
        const char* ligne1, const char* ligne2, const char* ligne3, int score) {   // CHANGÉ
        if (!SDL_SetRenderDrawColor(r, 5, 5, 25, 255) || !SDL_RenderClear(r)) return false;
        if (fond) {
            const SDL_FRect plein{ 0, 0, laargeur, haauteur };
            if (!SDL_RenderTexture(r, fond, nullptr, &plein)) return false;
        }
        if (bandeau) {
            const SDL_FRect haut{ 0, 60, laargeur, laargeur / 3.0f };
            if (!SDL_RenderTexture(r, bandeau, nullptr, &haut)) return false;
        }

        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)) return false;
        if (!SDL_SetRenderDrawColor(r, 0, 0, 0, 210)) return false;
        const SDL_FRect blocMessage{ 20, 285, laargeur - 40, 80 };
        const SDL_FRect blocRelance{ 20, 585, laargeur - 40, 80 };
        if (!SDL_RenderFillRect(r, &blocMessage)) return false;
        if (!SDL_RenderFillRect(r, &blocRelance)) return false;

        const std::string texteScore = "Score : " + std::to_string(score);                      // CHANGÉ
        return SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
            && texteCentre(r, 300, ligne1)
            && texteCentre(r, 330, ligne2)
            && texteCentre(r, 350, texteScore)                                               // CHANGÉ
            && texteCentre(r, 600, "Voulez-vous recommencer ?")
            && texteCentre(r, 630, ligne3)
            && SDL_RenderPresent(r);
    }

} // namespace

bool dessiner(SDL_Renderer* r, const Jeu& jeu, SDL_Texture* imageMissile, SDL_Texture* imageJoueur,
    const std::array<SDL_Texture*, nombreTypes>& imagesEnnemis,
    const std::array<Calque, 2>& plans, double camera,
    const Interface& ui, const Resultat& res) {
    if (jeu.ecran == Ecran::Menu) return dessinerMenu(r, ui);

    if (jeu.ecran == Ecran::Jeu && jeu.phase == Phase::Defaite)
        return dessinerFin(r, res.LOSE, res.iconeFF,
            "C'est dommage, vous avez rate la mission,",
            "votre vaisseau a explose.",
            "Appuyez sur Espace pour recommencer", jeu.score);               // CHANGÉ
    if (jeu.ecran == Ecran::Jeu && jeu.phase == Phase::Victoire)
        return dessinerFin(r, res.VICTORY, res.iconeGG,
            "Bien joue, vous avez reussi",
            "la mission !",
            "Appuyez sur Espace pour continuer", jeu.score);                 // CHANGÉ

    const bool victoire = jeu.phase == Phase::Victoire;
    if (!SDL_SetRenderDrawColor(r, 18, victoire ? 80 : 30, 48, 255) || !SDL_RenderClear(r))
        return false;

    for (const Calque& plan : plans)
        if (!dessinerCalque(r, plan, camera)) return false;

    // Joueur
    if (imageJoueur) {
        const SDL_FRect dest = rectangleCentre(jeu.joueur.corps.centre, jeu.joueur.corps.rayon);
        if (!SDL_RenderTexture(r, imageJoueur, nullptr, &dest)) return false;
    }
    else if (!SDL_SetRenderDrawColor(r, 120, 180, 255, 255)
        || !disque(r, jeu.joueur.corps.centre, static_cast<int>(jeu.joueur.corps.rayon)))
        return false;

    // Ennemis
    for (const Enemy& e : jeu.ennemis) {
        const std::size_t type = static_cast<std::size_t>(e.type);
        SDL_Texture* planche = imagesEnnemis[type];
        if (planche) {
            float largeurPlanche = 0, hauteurPlanche = 0;
            if (!SDL_GetTextureSize(planche, &largeurPlanche, &hauteurPlanche)) return false;

            const ConfigEnnemi& cfg = e.config();
            const float largCase = cfg.largeurCase;
            const bool uneSeuleLigne = cfg.hauteurCase <= 0.0f;
            const float hautCase = uneSeuleLigne ? hauteurPlanche : cfg.hauteurCase;

            SDL_FRect source{};
            if (uneSeuleLigne) {
                source = { largCase * static_cast<float>(e.sprite), 0.0f, largCase, hautCase };
            }
            else {
                const int colonnes = std::max(1, static_cast<int>(largeurPlanche / largCase));
                source = {
                    largCase * static_cast<float>(e.sprite % colonnes),
                    hautCase * static_cast<float>(e.sprite / colonnes),
                    largCase, hautCase
                };
            }

            const SDL_FRect destination = rectangleProportionnel(
                e.corps.centre, e.corps.rayon, largCase, hautCase
            );
            if (!SDL_RenderTexture(r, planche, &source, &destination)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 220, 70, 70, 255)
            || !disque(r, e.corps.centre, static_cast<int>(e.corps.rayon)))
            return false;
    }

    // Missiles
    for (const Missile& m : jeu.missiles) {
        if (imageMissile) {
            const SDL_FRect destination = rectangleCentre(m.corps.centre, m.corps.rayon);
            if (!SDL_RenderTexture(r, imageMissile, nullptr, &destination)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 255, 180, 65, 255)
            || !disque(r, m.corps.centre, static_cast<int>(m.corps.rayon)))
            return false;
    }

    // HUD
    const std::string info = "Vague : "
        + std::to_string(std::min(jeu.vagueCourante + 1, jeu.vagues.size()))
        + "/" + std::to_string(jeu.vagues.size())
        + "   Score : " + std::to_string(jeu.score);                   // CHANGÉ
    const char* aide = victoire ? "Victoire ! Espace : nouvelle partie"
        : "ZQSD : bouger  Espace : tirer  Echap : pause";
    if (!SDL_SetRenderDrawColor(r, 31, 44, 64, 255) || !SDL_RenderLine(r, 0, 740, 449, 740)
        || !SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
        || !SDL_RenderDebugText(r, 12, 748, info.c_str())
        || !SDL_RenderDebugText(r, 12, 770, aide))
        return false;

    // Barre de PV                                                                          
    {                                                                                       
        constexpr int pvMax = 10;                                                           
        const int pvActuels = std::clamp(static_cast<int>(jeu.joueur.pv), 0, pvMax);        
        const float ratio = static_cast<float>(pvActuels) / static_cast<float>(pvMax);      
        const SDL_FRect fond{ 250, 748, 190, 14 };                                          
        const SDL_FRect vie{ 250, 748, 190 * ratio, 14 };                                   
        const std::string textePV = "PV " + std::to_string(pvActuels)                       
            + "/" + std::to_string(pvMax);                          
        if (!SDL_SetRenderDrawColor(r, 60, 60, 60, 255) || !SDL_RenderFillRect(r, &fond)    
            || !SDL_SetRenderDrawColor(r, 220, 50, 50, 255) || !SDL_RenderFillRect(r, &vie) 
            || !SDL_SetRenderDrawColor(r, 240, 240, 240, 255)                               
            || !SDL_RenderRect(r, &fond)                                                    
            || !SDL_RenderDebugText(r, 250, 768, textePV.c_str()))                          
            return false;                                                                   
    }                                                                                       

    if (jeu.ecran == Ecran::Jeu && !bouton(r, ui.iconePause, boutonPause, "II")) return false;

    if (jeu.ecran == Ecran::Pause) {
        const SDL_FRect plein{ 0, 0, laargeur, haauteur };
        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
            || !SDL_SetRenderDrawColor(r, 0, 0, 0, 180)
            || !SDL_RenderFillRect(r, &plein)
            || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
            return false;

        if (!SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
            || !texteCentre(r, 250, "=== PAUSE ===")
            || !bouton(r, ui.boutonContinue, boutonContinue, "CONTINUE")
            || !bouton(r, ui.boutonMenu, boutonRetourMenu, "MENU")
            || !SDL_SetRenderDrawColor(r, 230, 230, 230, 255)
            || !texteCentre(r, 540, "Espace : reprendre")
            || !texteCentre(r, 565, "Echap : menu (partie non sauvegardee)"))
            return false;
    }

    return SDL_RenderPresent(r);
}