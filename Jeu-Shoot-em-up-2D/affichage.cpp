#include "affichage.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

namespace {

SDL_FRect rectangleProportionnel(Point centre, double rayon, float largeurSource, float hauteurSource) {
    const float base = static_cast<float>(3.0 * rayon);
    const float ratio = (hauteurSource > 0.0f) ? (largeurSource / hauteurSource) : 1.0f;
    float w = base;
    float h = base;
    if (ratio >= 1.0f) w = base * ratio;
    else h = base / ratio;

    return {
        static_cast<float>(centre.x) - w / 2.0f,
        static_cast<float>(centre.y) - h / 2.0f,
        w, h
    };
}

SDL_FRect rectangleCentre(Point centre, float cote) {
    return {
        static_cast<float>(centre.x) - cote / 2.0f,
        static_cast<float>(centre.y) - cote / 2.0f,
        cote, cote
    };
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

bool texteMultiLigne(SDL_Renderer* r, float x, float y, const std::string& texte,
                     std::size_t maxChars, float interligne) {
    std::size_t pos = 0;
    float ligneY = y;
    while (pos < texte.size()) {
        std::size_t longueur = std::min(maxChars, texte.size() - pos);
        if (pos + longueur < texte.size()) {
            const std::size_t espace = texte.rfind(' ', pos + longueur);
            if (espace != std::string::npos && espace > pos) {
                longueur = espace - pos;
            }
        }
        const std::string morceau = texte.substr(pos, longueur);
        if (!SDL_RenderDebugText(r, x, ligneY, morceau.c_str())) return false;
        pos += longueur;
        while (pos < texte.size() && texte[pos] == ' ') ++pos;
        ligneY += interligne;
    }
    return true;
}

bool bouton(SDL_Renderer* r, SDL_Texture* image, const SDL_FRect& zone, const char* secours) {
    if (image) return SDL_RenderTexture(r, image, nullptr, &zone);
    return SDL_SetRenderDrawColor(r, 40, 40, 40, 255) && SDL_RenderFillRect(r, &zone)
           && SDL_SetRenderDrawColor(r, 220, 220, 220, 255) && SDL_RenderRect(r, &zone)
           && SDL_RenderDebugText(r, zone.x + 8, zone.y + zone.h / 2 - 4, secours);
}

bool dessinerIconeMusique(SDL_Renderer* r, SDL_Texture* iconeMusique, bool musiqueCoupee) {
    if (!iconeMusique) return true;
    float w = 0, h = 0;
    if (!SDL_GetTextureSize(iconeMusique, &w, &h)) return false;
    const float moitie = w / 2.0f;
    const SDL_FRect source{ musiqueCoupee ? moitie : 0.0f, 0.0f, moitie, h };
    return SDL_RenderTexture(r, iconeMusique, &source, &boutonMusique);
}

bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double camera) {
    if (!plan.texture) return true;
    const double decalage = std::fmod(camera * plan.facteur, haauteur);
    SDL_FRect destination{ 0, static_cast<float>(decalage), laargeur, haauteur };
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.y -= haauteur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

bool dessinerMenu(SDL_Renderer* r, const Jeu& jeu, const Interface& ui, bool musiqueCoupee) {
    if (!SDL_SetRenderDrawColor(r, 5, 5, 25, 255) || !SDL_RenderClear(r)) return false;
    if (ui.fondMenu) {
        const SDL_FRect plein{ 0, 0, laargeur, haauteur };
        if (!SDL_RenderTexture(r, ui.fondMenu, nullptr, &plein)) return false;
    }
    else if (!bouton(r, nullptr, boutonPlay, "PLAY")) {
        return false;
    }

    if (!dessinerIconeMusique(r, ui.iconeMusique, musiqueCoupee)) return false;

    if (!jeu.erreurChargement.empty()) {
        const SDL_FRect cadre{ 18, 505, laargeur - 36, 130 };
        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
            || !SDL_SetRenderDrawColor(r, 90, 12, 18, 230)
            || !SDL_RenderFillRect(r, &cadre)
            || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE)
            || !SDL_SetRenderDrawColor(r, 255, 90, 90, 255)
            || !SDL_RenderRect(r, &cadre)
            || !SDL_SetRenderDrawColor(r, 255, 220, 220, 255)
            || !texteCentre(r, 518, "ERREUR FICHIER DE VAGUE")
            || !texteMultiLigne(r, 30, 542, jeu.erreurChargement, 48, 16.0f)
            || !SDL_SetRenderDrawColor(r, 255, 230, 130, 255)
            || !texteCentre(r, 614, "Corrigez le fichier puis appuyez sur R"))
            return false;
    }

    if (jeu.afficherCommandes) {
        const SDL_FRect panneau{ 24, 170, laargeur - 48, 320 };
        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
            || !SDL_SetRenderDrawColor(r, 10, 16, 36, 238)
            || !SDL_RenderFillRect(r, &panneau)
            || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE)
            || !SDL_SetRenderDrawColor(r, 140, 190, 255, 255)
            || !SDL_RenderRect(r, &panneau)
            || !SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
            || !texteCentre(r, 192, "=== COMMANDES ===")
            || !SDL_RenderDebugText(r, 44, 230, "ZQSD / Fleches : se deplacer")
            || !SDL_RenderDebugText(r, 44, 258, "Espace         : tirer (maintenir)")
            || !SDL_RenderDebugText(r, 44, 286, "Echap          : pause / menu")
            || !SDL_RenderDebugText(r, 44, 314, "M              : musique on/off")
            || !SDL_RenderDebugText(r, 44, 342, "F3             : affichage debug")
            || !SDL_RenderDebugText(r, 44, 370, "R (au menu)    : recharger vagues")
            || !SDL_SetRenderDrawColor(r, 180, 210, 255, 255)
            || !texteCentre(r, 445, "C ou Echap : fermer"))
            return false;
    }

    const SDL_FRect bandeauBas{ 0, 725, laargeur, 75 };
    if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
        || !SDL_SetRenderDrawColor(r, 0, 0, 0, 185)
        || !SDL_RenderFillRect(r, &bandeauBas)
        || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
        return false;

    return SDL_SetRenderDrawColor(r, 235, 235, 235, 255)
           && texteCentre(r, 738, "Clic / Espace : jouer   C : commandes")
           && texteCentre(r, 762, "R : recharger vagues    Echap : quitter")
           && SDL_RenderPresent(r);
}

bool dessinerFin(SDL_Renderer* r, SDL_Texture* fond, SDL_Texture* bandeau,
                 const char* ligne1, const char* ligne2, int score,
                 SDL_Texture* iconeMusique, bool musiqueCoupee) {
    if (!SDL_SetRenderDrawColor(r, 5, 5, 25, 255) || !SDL_RenderClear(r)) return false;
    if (fond) {
        const SDL_FRect plein{ 0, 0, laargeur, haauteur };
        if (!SDL_RenderTexture(r, fond, nullptr, &plein)) return false;
    }
    if (bandeau) {
        const SDL_FRect haut{ 0, 60, laargeur, laargeur / 3.0f };
        if (!SDL_RenderTexture(r, bandeau, nullptr, &haut)) return false;
    }

    if (!dessinerIconeMusique(r, iconeMusique, musiqueCoupee)) return false;

    const SDL_FRect blocMessage{ 20, 280, laargeur - 40, 105 };
    const SDL_FRect blocRelance{ 20, 580, laargeur - 40, 95 };
    if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
        || !SDL_SetRenderDrawColor(r, 0, 0, 0, 215)
        || !SDL_RenderFillRect(r, &blocMessage)
        || !SDL_RenderFillRect(r, &blocRelance)
        || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
        return false;

    const std::string texteScore = "Score final : " + std::to_string(score);
    return SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
           && texteCentre(r, 298, ligne1)
           && texteCentre(r, 324, ligne2)
           && SDL_SetRenderDrawColor(r, 255, 225, 110, 255)
           && texteCentre(r, 356, texteScore)
           && SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
           && texteCentre(r, 596, "Espace / Entree : rejouer")
           && texteCentre(r, 626, "Echap : retour au menu")
           && SDL_RenderPresent(r);
}

bool dessinerBarreBoss(SDL_Renderer* r, const Enemy& boss) {
    const int pvMax = std::max(1, boss.secondePhase ? boss.pvInitiaux * 2 : boss.pvInitiaux);
    const float ratio = std::clamp(
        static_cast<float>(boss.pv) / static_cast<float>(pvMax),
        0.0f, 1.0f
        );
    // Décalée entre boutonMusique (10..50) et boutonPause (400..440)
    const SDL_FRect fond{ 60, 14, 330, 18 };
    const SDL_FRect vie{ 60, 14, 330.0f * ratio, 18 };
    const std::string titre = boss.secondePhase
                                  ? ("TROU BLANC (" + std::to_string(boss.pv) + "/" + std::to_string(pvMax) + ")")
                                  : ("TROU NOIR (" + std::to_string(boss.pv) + "/" + std::to_string(pvMax) + ")");

    return SDL_SetRenderDrawColor(r, 35, 15, 35, 255) && SDL_RenderFillRect(r, &fond)
           && SDL_SetRenderDrawColor(r,
                                     boss.secondePhase ? 120 : 165,
                                     boss.secondePhase ? 190 : 50,
                                     boss.secondePhase ? 235 : 220, 255)
           && SDL_RenderFillRect(r, &vie)
           && SDL_SetRenderDrawColor(r, 240, 240, 240, 255) && SDL_RenderRect(r, &fond)
           && SDL_RenderDebugText(r, 68, 19, titre.c_str());
}

bool dessinerDebug(SDL_Renderer* r, const Jeu& jeu, double msRendu) {
    const SDL_FRect fond{ 8, 56, 380, 82 };
    if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
        || !SDL_SetRenderDrawColor(r, 0, 0, 0, 185)
        || !SDL_RenderFillRect(r, &fond)
        || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
        return false;

    std::ostringstream ligneTemps;
    ligneTemps << std::fixed << std::setprecision(1)
               << "Temps: " << jeu.tempsVague << "s  Dist: "
               << static_cast<int>(jeu.tempsVague * Jeu::vitesseDefilement) << " px";

    std::string ligneProchain = "Prochain: aucun";
    if (jeu.vagueCourante < jeu.vagues.size()) {
        const Vague& niv = jeu.vagues[jeu.vagueCourante];
        if (jeu.prochaine < niv.apparitions.size()) {
            const Apparition& a = niv.apparitions[jeu.prochaine];
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1)
                << "Prochain: " << nomType(a.type) << " @" << a.delai << "s ("
                << static_cast<int>(a.position.x) << "," << static_cast<int>(a.position.y) << ")";
            ligneProchain = oss.str();
        }
    }

    const std::string ligneEntites = "Ennemis: " + std::to_string(jeu.ennemis.size())
                                     + "  Tirs J: " + std::to_string(jeu.missiles.size())
                                     + "  Tirs E: " + std::to_string(jeu.missilesEnnemis.size());

    std::ostringstream lignePerf;
    lignePerf << std::fixed << std::setprecision(2) << "Rendu frame: " << msRendu << " ms";

    return SDL_SetRenderDrawColor(r, 120, 255, 160, 255)
           && SDL_RenderDebugText(r, 16, 62, ligneTemps.str().c_str())
           && SDL_RenderDebugText(r, 16, 80, ligneProchain.c_str())
           && SDL_RenderDebugText(r, 16, 98, ligneEntites.c_str())
           && SDL_RenderDebugText(r, 16, 116, lignePerf.str().c_str());
}

} // namespace

bool dessiner(SDL_Renderer* r, const Jeu& jeu,
              SDL_Texture* imageMissile, SDL_Texture* imageJoueur,
              const std::array<SDL_Texture*, nombreTypes>& imagesEnnemis,
              SDL_Texture* imageMissileEnnemi, SDL_Texture* imageMissileBoss,
              const std::array<Calque, 2>& plans, double camera,
              const Interface& ui, const Resultat& res,
              double msRendu, bool musiqueCoupee) {
    if (jeu.ecran == Ecran::Menu) return dessinerMenu(r, jeu, ui, musiqueCoupee);

    if (jeu.ecran == Ecran::Jeu && jeu.phase == Phase::Defaite)
        return dessinerFin(r, res.LOSE, res.iconeFF,
                           "C'est dommage, vous avez rate la mission,",
                           "votre vaisseau a explose.", jeu.score,
                           ui.iconeMusique, musiqueCoupee);
    if (jeu.ecran == Ecran::Jeu && jeu.phase == Phase::Victoire)
        return dessinerFin(r, res.VICTORY, res.iconeGG,
                           "Bien joue, vous avez reussi",
                           "la mission !", jeu.score,
                           ui.iconeMusique, musiqueCoupee);

    if (!SDL_SetRenderDrawColor(r, 10, 18, 36, 255) || !SDL_RenderClear(r))
        return false;

    for (const Calque& plan : plans)
        if (!dessinerCalque(r, plan, camera)) return false;

    // Joueur (clignotement pendant l'invulnérabilité)
    const bool afficherJoueur = !jeu.joueur.estInvulnerable()
                                || (static_cast<int>(jeu.joueur.tempsInvulnerable * 16.0) % 2 == 0);
    if (afficherJoueur) {
        if (imageJoueur) {
            const SDL_FRect dest = rectangleCentre(
                jeu.joueur.corps.centre, static_cast<float>(3.0 * jeu.joueur.corps.rayon)
                );
            if (!SDL_RenderTexture(r, imageJoueur, nullptr, &dest)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 120, 180, 255, 255)
                 || !disque(r, jeu.joueur.corps.centre, static_cast<int>(jeu.joueur.corps.rayon)))
            return false;
    }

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

        // Indice visuel d'impact reçu
        if (e.tempsFlash > 0.0) {
            if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
                || !SDL_SetRenderDrawColor(r, 255, 255, 255, 160)
                || !disque(r, e.corps.centre, static_cast<int>(e.corps.rayon * 0.7))
                || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
                return false;
        }
    }

    // Missiles du joueur
    for (const Missile& m : jeu.missiles) {
        if (imageMissile) {
            const SDL_FRect destination = rectangleCentre(m.corps.centre, tailleMissileJoueur);
            if (!SDL_RenderTexture(r, imageMissile, nullptr, &destination)) return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 110, 220, 255, 255)
                 || !disque(r, m.corps.centre, static_cast<int>(m.corps.rayon)))
            return false;
    }

    // Missiles ennemis et missiles du boss
    for (const Missile& m : jeu.missilesEnnemis) {
        if (m.estBoss) {
            if (imageMissileBoss) {
                float w = 0.0f, h = 0.0f;
                if (!SDL_GetTextureSize(imageMissileBoss, &w, &h)) return false;
                const SDL_FRect destination = rectangleProportionnel(m.corps.centre, m.corps.rayon, w, h);
                if (!SDL_RenderTexture(r, imageMissileBoss, nullptr, &destination)) return false;
            }
            else {
                // Secours visuel : orbe violet (Trou Noir) puis bleu-blanc (Trou Blanc)
                const bool phase2 = (m.sprite != 0);
                if (!SDL_SetRenderDrawColor(r, phase2 ? 110 : 170, phase2 ? 200 : 45, 255, 255)
                    || !disque(r, m.corps.centre, static_cast<int>(m.corps.rayon))
                    || !SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
                    || !disque(r, m.corps.centre, std::max(3, static_cast<int>(m.corps.rayon * 0.5))))
                    return false;
            }
        }
        else if (imageMissileEnnemi) {
            const int idx = std::clamp(m.sprite, 0, 3);
            const SDL_FRect source{ 20.0f * static_cast<float>(idx), 0.0f, 20.0f, 50.0f };
            const float w = 20.0f * 0.8f;
            const float h = 50.0f * 0.8f;
            const SDL_FRect destination{
                static_cast<float>(m.corps.centre.x) - w / 2.0f,
                static_cast<float>(m.corps.centre.y) - h / 2.0f,
                w, h
            };
            const SDL_FlipMode sens = (idx == 3) ? SDL_FLIP_NONE : SDL_FLIP_VERTICAL;
            if (!SDL_RenderTextureRotated(r, imageMissileEnnemi, &source, &destination, 0.0, nullptr, sens))
                return false;
        }
        else if (!SDL_SetRenderDrawColor(r, 255, 55, 95, 255)
                 || !disque(r, m.corps.centre, static_cast<int>(m.corps.rayon))
                 || !SDL_SetRenderDrawColor(r, 255, 240, 240, 255)
                 || !disque(r, m.corps.centre, std::max(2, static_cast<int>(m.corps.rayon * 0.45))))
            return false;
    }

    // Flash visuel lorsque le joueur reçoit un coup
    if (jeu.joueur.tempsFlashDegats > 0.0) {
        const SDL_FRect bord{ 0, 0, laargeur, static_cast<float>(Jeu::limiteBas) };
        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
            || !SDL_SetRenderDrawColor(r, 255, 40, 40, 85)
            || !SDL_RenderFillRect(r, &bord)
            || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
            return false;
    }

    // Icône musique (fixe en haut à gauche)
    if (!dessinerIconeMusique(r, ui.iconeMusique, musiqueCoupee)) return false;

    // Barre de vie du boss si présent
    if (const Enemy* boss = jeu.bossActif()) {
        if (!dessinerBarreBoss(r, *boss)) return false;
    }

    // Mode Debug (F3)
    if (jeu.modeDebug) {
        if (!dessinerDebug(r, jeu, msRendu)) return false;
    }

    // HUD fixe en bas de l'écran
    {
        const SDL_FRect fondHud{ 0, static_cast<float>(Jeu::limiteBas), laargeur,
                                haauteur - static_cast<float>(Jeu::limiteBas) };
        if (!SDL_SetRenderDrawColor(r, 15, 22, 38, 255) || !SDL_RenderFillRect(r, &fondHud)
            || !SDL_SetRenderDrawColor(r, 60, 85, 120, 255)
            || !SDL_RenderLine(r, 0, static_cast<float>(Jeu::limiteBas),
                               laargeur, static_cast<float>(Jeu::limiteBas)))
            return false;

        int pourcent = 100;
        if (jeu.vagueCourante < jeu.vagues.size()) {
            const Vague& niv = jeu.vagues[jeu.vagueCourante];
            if (!niv.apparitions.empty()) {
                const double delaiFin = niv.apparitions.back().delai;
                if (delaiFin > 0.0) {
                    pourcent = std::clamp(
                        static_cast<int>((jeu.tempsVague / delaiFin) * 100.0), 0, 100
                        );
                }
            }
        }

        const std::string ligne1 = "Vague "
                                   + std::to_string(std::min(jeu.vagueCourante + 1, jeu.vagues.size()))
                                   + "/" + std::to_string(jeu.vagues.size())
                                   + "  Score:" + std::to_string(jeu.score);
        const std::string ligne2 = "Prog:" + std::to_string(pourcent) + "%";

        const int pvActuels = std::clamp(jeu.joueur.pv, 0, Hero::pvMax);
        const float ratioPv = static_cast<float>(pvActuels) / static_cast<float>(Hero::pvMax);
        const SDL_FRect barreFond{ 260, 746, 178, 12 };
        const SDL_FRect barreVie{ 260, 746, 178.0f * ratioPv, 12 };
        const std::string textePv = "PV " + std::to_string(pvActuels) + "/" + std::to_string(Hero::pvMax);

        if (!SDL_SetRenderDrawColor(r, 240, 240, 240, 255)
            || !SDL_RenderDebugText(r, 12, 748, ligne1.c_str())
            || !SDL_RenderDebugText(r, 12, 766, ligne2.c_str())
            || !SDL_SetRenderDrawColor(r, 60, 60, 60, 255) || !SDL_RenderFillRect(r, &barreFond)
            || !SDL_SetRenderDrawColor(r, pvActuels <= 3 ? 255 : 220, 50, 50, 255)
            || !SDL_RenderFillRect(r, &barreVie)
            || !SDL_SetRenderDrawColor(r, 235, 235, 235, 255) || !SDL_RenderRect(r, &barreFond)
            || !SDL_RenderDebugText(r, 260, 764, textePv.c_str())
            || !SDL_SetRenderDrawColor(r, 175, 195, 220, 255)
            || !SDL_RenderDebugText(r, 12, 784, "ZQSD:bouger  Espace:tir  F3:debug  Echap:pause"))
            return false;
    }

    if (jeu.ecran == Ecran::Jeu && !bouton(r, ui.iconePause, boutonPause, "II")) return false;

    if (jeu.ecran == Ecran::Pause) {
        const SDL_FRect plein{ 0, 0, laargeur, haauteur };
        if (!SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND)
            || !SDL_SetRenderDrawColor(r, 0, 0, 0, 185)
            || !SDL_RenderFillRect(r, &plein)
            || !SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE))
            return false;

        if (!SDL_SetRenderDrawColor(r, 255, 255, 255, 255)
            || !texteCentre(r, 250, "=== PAUSE ===")
            || !bouton(r, ui.boutonContinue, boutonContinue, "CONTINUE")
            || !bouton(r, ui.boutonMenu, boutonRetourMenu, "MENU")
            || !SDL_SetRenderDrawColor(r, 230, 230, 230, 255)
            || !texteCentre(r, 540, "Espace / Entree : reprendre")
            || !texteCentre(r, 565, "Echap : menu (partie non sauvegardee)"))
            return false;

        // Réaffiche l'icône musique au-dessus du voile de pause
        if (!dessinerIconeMusique(r, ui.iconeMusique, musiqueCoupee)) return false;
    }

    return SDL_RenderPresent(r);
}