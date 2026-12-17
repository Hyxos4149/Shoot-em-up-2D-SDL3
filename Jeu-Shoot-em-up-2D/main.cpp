#include "Jeu.h"
#include "affichage.h"
#include "Musique.h"
#include <SDL3/SDL.h>
#include "SDL3_image/SDL_image.h"
#include "vagues.h"
#include <algorithm>
#include <array>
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

static bool dans(const SDL_FRect& z, float x, float y) {
    return x >= z.x && x <= z.x + z.w && y >= z.y && y <= z.y + z.h;
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("La city des Stars", 450, 800, 0, &fenetre, &rendu)) {
        SDL_Log("Creation : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Jeu jeu;   // démarre sur l'écran Menu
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

    // Une planche par type d'ennemi (remplace les noms de fichiers par les tiens)
    std::array<SDL_Texture*, nombreTypes> imagesEnnemis{};
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Asteroide)] = chargerImage(rendu, "asteroides.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Planete)] = chargerImage(rendu, "CelestialObjects.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Etoile)] = chargerImage(rendu, "etoiles.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::TrouNoir)] = chargerImage(rendu, "boss.png");

    Interface ui;
    ui.fondMenu = chargerImage(rendu, "menu.png");
    ui.iconePause = chargerImage(rendu, "pause.png");
    ui.boutonMenu = chargerImage(rendu, "bouton_menu.png");
    ui.boutonContinue = chargerImage(rendu, "bouton_continue.png");
    ui.iconeMusique = chargerImage(rendu, "music-ico.png");

    std::array<Calque, 2> plans{ {
        { "twinkle_space_black.png", 0.25 },
        { "parallaxe_galaxie.png",   0.60 },
        } };
    for (Calque& plan : plans) plan.texture = chargerImage(rendu, plan.fichier);

    Resultat res;
    res.VICTORY = chargerImage(rendu, "VICTORY.png");
    res.LOSE = chargerImage(rendu, "LOSE.png");
    res.iconeGG = chargerImage(rendu, "GG.png");
    res.iconeFF = chargerImage(rendu, "FF.png");

    // Musique : playlist musique/1.mp3 à musique/10.mp3   // CHANGÉ (ligne 1 : commentaire corrigé)
    Musique musique;
    musique.initialiser(std::string(base) + "assets/");   // CHANGÉ (ligne 2 : base déjà vérifiée plus haut)
    musique.demarrer();

    double camera = 0;
    constexpr double pas = 1.0 / 120.0;
    double reserve = 0;
    Uint64 precedent = SDL_GetTicksNS();
    bool actif = true;
    int sortie = 0;

    while (actif) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                actif = false;
            }
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
                const float mx = e.button.x, my = e.button.y;
                // L'icône musique est prioritaire, sur tous les écrans, sans parallaxe
                if (dans(boutonMusique, mx, my)) {
                    musique.basculerPause();
                    continue;
                }
                switch (jeu.ecran) {
                case Ecran::Menu:
                    if (dans(boutonPlay, mx, my)) jeu.jouer();
                    break;
                case Ecran::Jeu:
                    if (dans(boutonPause, mx, my)) jeu.pause();
                    break;
                case Ecran::Pause:
                    if (dans(boutonContinue, mx, my)) jeu.reprendre();
                    else if (dans(boutonRetourMenu, mx, my)) jeu.menu();
                    break;
                }
            }
            else if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                switch (e.key.scancode) {
                case SDL_SCANCODE_M:
                    musique.basculerPause();
                    break;
                case SDL_SCANCODE_SPACE:
                    if (jeu.ecran == Ecran::Menu) jeu.jouer();
                    else if (jeu.ecran == Ecran::Pause) jeu.reprendre();
                    else jeu.espace();
                    break;
                case SDL_SCANCODE_RETURN:
                case SDL_SCANCODE_KP_ENTER:
                    if (jeu.ecran == Ecran::Menu) jeu.jouer();
                    else if (jeu.ecran == Ecran::Pause) jeu.reprendre();
                    break;
                case SDL_SCANCODE_ESCAPE:
                    if (jeu.ecran == Ecran::Menu) actif = false;      // Menu : Echap = quitter
                    else if (jeu.ecran == Ecran::Jeu) jeu.pause();    // Jeu : Echap = pause
                    else jeu.menu();                                  // Pause : Echap = menu
                    break;
                default:
                    break;
                }
            }
        }
        if (!actif) break;

        musique.mettreAJour();   // CHANGÉ (ligne 3) : passe à la piste suivante quand une piste se termine

        const Uint64 maintenant = SDL_GetTicksNS();
        const double ecoule = std::min((maintenant - precedent) / 1.0e9, 0.1);
        precedent = maintenant;

        if (jeu.ecran == Ecran::Jeu) {   // menu et pause : tout est figé
            reserve += ecoule;
            const bool* touches = SDL_GetKeyboardState(nullptr);
            const int dx = touches[SDL_SCANCODE_D] - touches[SDL_SCANCODE_A];
            const int dy = touches[SDL_SCANCODE_S] - touches[SDL_SCANCODE_W];
            camera += 200.0 * ecoule;
            while (reserve >= pas) {
                jeu.avancer(pas, dx, dy);
                reserve -= pas;
            }
        }
        else {
            reserve = 0;
        }

        // CHANGÉ (ligne 4) : ajout de musique.estEnPause() pour afficher l'état de l'icône
        if (!dessiner(rendu, jeu, imageMissile, imageJoueur, imagesEnnemis, plans, camera, ui, res,
            musique.estEnPause())) {
            SDL_Log("Affichage : %s", SDL_GetError());
            sortie = 1;
            break;
        }
        SDL_Delay(8);
    }

    musique.liberer();
    SDL_DestroyTexture(imageMissile);
    SDL_DestroyTexture(imageJoueur);
    for (SDL_Texture* planche : imagesEnnemis) SDL_DestroyTexture(planche);
    SDL_DestroyTexture(ui.fondMenu);
    SDL_DestroyTexture(ui.iconePause);
    SDL_DestroyTexture(ui.boutonMenu);
    SDL_DestroyTexture(ui.boutonContinue);
    SDL_DestroyTexture(ui.iconeMusique);
    for (Calque& plan : plans) SDL_DestroyTexture(plan.texture);
    SDL_DestroyTexture(res.VICTORY);
    SDL_DestroyTexture(res.LOSE);
    SDL_DestroyTexture(res.iconeGG);
    SDL_DestroyTexture(res.iconeFF);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return sortie;
}