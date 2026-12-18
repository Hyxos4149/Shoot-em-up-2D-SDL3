#include "Jeu.h"
#include "affichage.h"
#include "Musique.h"
#include "vagues.h"
#include <SDL3/SDL.h>
#include "SDL3_image/SDL_image.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

namespace {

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

bool dans(const SDL_FRect& z, float x, float y) {
    return x >= z.x && x <= z.x + z.w && y >= z.y && y <= z.y + z.h;
}

void rechargerNiveaux(Jeu& jeu, const std::string& dossierVagues) {
    std::string erreur;
    if (chargerVagues(dossierVagues, jeu.vagues, erreur)) {
        jeu.erreurChargement.clear();
    }
    else {
        jeu.erreurChargement = erreur;
        SDL_Log("Vagues : %s", erreur.c_str());
    }
}

// Gestionnaire audio SDL3 : bruitages .wav dans assets/sons/ (avec bip de secours)
struct AudioJeu {
    enum Id { Tir, TirEnnemi, Impact, Destruction, DegatJoueur, NbSons };

    struct Effet {
        SDL_AudioStream* flux = nullptr;
        std::vector<Uint8> donnees;
    };

    SDL_AudioDeviceID peripherique = 0;
    std::array<Effet, NbSons> effets{};

    static std::vector<Uint8> creerBipSecours(float freqDebut, float freqFin, float duree, float volume) {
        constexpr int taux = 44100;
        const int n = static_cast<int>(duree * taux);
        std::vector<float> echantillons(n);
        float phase = 0.0f;
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(std::max(1, n));
            const float freq = freqDebut + (freqFin - freqDebut) * t;
            phase += 2.0f * 3.14159265f * freq / static_cast<float>(taux);
            echantillons[i] = std::sin(phase) * (1.0f - t) * volume;
        }
        const Uint8* debut = reinterpret_cast<const Uint8*>(echantillons.data());
        return std::vector<Uint8>(debut, debut + echantillons.size() * sizeof(float));
    }

    void chargerSon(Id id, const std::string& dossierAssets, const char* fichierWav,
                    float freqDebut, float freqFin, float duree, float volume) {
        if (!peripherique) return;

        Effet& effet = effets[id];
        const std::string chemin = dossierAssets + fichierWav;

        SDL_AudioSpec spec{};
        Uint8* brut = nullptr;
        Uint32 taille = 0;

        if (SDL_LoadWAV(chemin.c_str(), &spec, &brut, &taille)) {
            effet.donnees.assign(brut, brut + taille);
            SDL_free(brut);
        }
        else {
            SDL_Log("Son %s absent (%s) -> bip de secours utilise", chemin.c_str(), SDL_GetError());
            spec = { SDL_AUDIO_F32, 1, 44100 };
            effet.donnees = creerBipSecours(freqDebut, freqFin, duree, volume);
        }

        effet.flux = SDL_CreateAudioStream(&spec, nullptr);
        if (effet.flux && !SDL_BindAudioStream(peripherique, effet.flux)) {
            SDL_Log("Liaison audio %s : %s", fichierWav, SDL_GetError());
            SDL_DestroyAudioStream(effet.flux);
            effet.flux = nullptr;
        }
    }

    void initialiser(const std::string& dossierAssets) {
        peripherique = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!peripherique) {
            SDL_Log("Audio indisponible (mode silencieux) : %s", SDL_GetError());
            return;
        }
        SDL_ResumeAudioDevice(peripherique);

        chargerSon(Tir,         dossierAssets, "sons/tir.wav",         900.0f, 320.0f, 0.06f, 0.14f);
        chargerSon(TirEnnemi,   dossierAssets, "sons/tir_ennemi.wav",  520.0f, 260.0f, 0.06f, 0.09f);
        chargerSon(Impact,      dossierAssets, "sons/impact.wav",      420.0f, 220.0f, 0.05f, 0.16f);
        chargerSon(Destruction, dossierAssets, "sons/destruction.wav", 240.0f,  60.0f, 0.14f, 0.22f);
        chargerSon(DegatJoueur, dossierAssets, "sons/degat.wav",       180.0f,  90.0f, 0.18f, 0.25f);
    }

    void jouer(Id id) const {
        const Effet& effet = effets[id];
        if (!effet.flux || effet.donnees.empty()) return;
        SDL_ClearAudioStream(effet.flux);
        SDL_PutAudioStreamData(effet.flux, effet.donnees.data(),
                               static_cast<int>(effet.donnees.size()));
    }

    void traiter(EvenementsAudio& ev) const {
        if (ev.tir)         jouer(Tir);
        if (ev.tirEnnemi)   jouer(TirEnnemi);
        if (ev.impact)      jouer(Impact);
        if (ev.destruction) jouer(Destruction);
        if (ev.degatJoueur) jouer(DegatJoueur);
        ev = EvenementsAudio{};
    }

    void detruire() {
        for (Effet& effet : effets) {
            if (effet.flux) {
                SDL_DestroyAudioStream(effet.flux);
                effet.flux = nullptr;
            }
        }
        if (peripherique) {
            SDL_CloseAudioDevice(peripherique);
            peripherique = 0;
        }
    }
};

} // namespace

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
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

    const char* base = SDL_GetBasePath();
    const std::string dossierAssets = base ? (std::string(base) + "assets/") : "assets/";
    const std::string dossierVagues = dossierAssets + "vagues/";

    AudioJeu audio;
    audio.initialiser(dossierAssets);

    Jeu jeu;
    rechargerNiveaux(jeu, dossierVagues);

    SDL_Texture* imageMissile       = chargerImage(rendu, "bullet.png");
    SDL_Texture* imageMissileEnnemi = chargerImage(rendu, "bullet_enemy.png");
    SDL_Texture* imageMissileBoss = chargerImage(rendu, "bullet_boss.png");
    SDL_Texture* imageJoueur        = chargerImage(rendu, "chara.png");

    std::array<SDL_Texture*, nombreTypes> imagesEnnemis{};
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Asteroide)] = chargerImage(rendu, "asteroides.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Planete)]   = chargerImage(rendu, "CelestialObjects.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::Etoile)]    = chargerImage(rendu, "etoiles.png");
    imagesEnnemis[static_cast<std::size_t>(TypeEnnemi::TrouNoir)]  = chargerImage(rendu, "boss.png");

    Interface ui;
    ui.fondMenu       = chargerImage(rendu, "menu.png");
    ui.iconePause     = chargerImage(rendu, "pause.png");
    ui.boutonMenu     = chargerImage(rendu, "bouton_menu.png");
    ui.boutonContinue = chargerImage(rendu, "bouton_continue.png");
    ui.iconeMusique   = chargerImage(rendu, "music-ico.png");

    std::array<Calque, 2> plans{ {
        { "twinkle_space_black.png", 0.25 },
        { "parallaxe_galaxie.png",   0.60 },
        } };
    for (Calque& plan : plans) plan.texture = chargerImage(rendu, plan.fichier);

    Resultat res;
    res.VICTORY = chargerImage(rendu, "VICTORY.png");
    res.LOSE    = chargerImage(rendu, "LOSE.png");
    res.iconeGG = chargerImage(rendu, "GG.png");
    res.iconeFF = chargerImage(rendu, "FF.png");

    // Playlist musique/1.mp3 à musique/10.mp3
    Musique musique;
    musique.initialiser(dossierAssets);
    musique.demarrer();

    double camera = 0.0;
    constexpr double pas = 1.0 / 120.0;
    double reserve = 0.0;
    double msRendu = 0.0;
    Uint64 precedent = SDL_GetTicksNS();
    bool actif = true;
    int sortie = 0;

    auto lancerDepuisMenu = [&]() {
        rechargerNiveaux(jeu, dossierVagues);
        if (jeu.erreurChargement.empty()) {
            camera = 0.0;
            jeu.jouer();
        }
    };

    while (actif) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                actif = false;
            }
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
                const float mx = e.button.x, my = e.button.y;
                if (dans(boutonMusique, mx, my)) {
                    musique.basculerPause();
                    continue;
                }
                switch (jeu.ecran) {
                case Ecran::Menu:
                    if (!jeu.afficherCommandes && dans(boutonPlay, mx, my)) lancerDepuisMenu();
                    break;
                case Ecran::Jeu:
                    if (!jeu.estEnFinDePartie() && dans(boutonPause, mx, my)) jeu.pause();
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
                    if (jeu.ecran == Ecran::Menu) lancerDepuisMenu();
                    else if (jeu.ecran == Ecran::Pause) jeu.reprendre();
                    else jeu.espace();
                    break;
                case SDL_SCANCODE_RETURN:
                case SDL_SCANCODE_KP_ENTER:
                    if (jeu.ecran == Ecran::Menu) lancerDepuisMenu();
                    else if (jeu.ecran == Ecran::Pause) jeu.reprendre();
                    else if (jeu.estEnFinDePartie()) jeu.recommencer();
                    break;
                case SDL_SCANCODE_ESCAPE:
                    if (jeu.ecran == Ecran::Menu) {
                        if (jeu.afficherCommandes) jeu.afficherCommandes = false;
                        else actif = false;
                    }
                    else if (jeu.ecran == Ecran::Jeu) {
                        if (jeu.estEnFinDePartie()) jeu.menu();
                        else jeu.pause();
                    }
                    else {
                        jeu.menu();
                    }
                    break;
                case SDL_SCANCODE_C:
                    if (jeu.ecran == Ecran::Menu) jeu.afficherCommandes = !jeu.afficherCommandes;
                    break;
                case SDL_SCANCODE_R:
                    if (jeu.ecran == Ecran::Menu) rechargerNiveaux(jeu, dossierVagues);
                    break;
                case SDL_SCANCODE_F3:
                    jeu.modeDebug = !jeu.modeDebug;
                    break;
                default:
                    break;
                }
            }
        }
        if (!actif) break;

        musique.mettreAJour();

        const Uint64 maintenant = SDL_GetTicksNS();
        const double ecoule = std::min((maintenant - precedent) / 1.0e9, 0.1);
        precedent = maintenant;

        if (jeu.ecran == Ecran::Jeu && !jeu.estEnFinDePartie()) {
            reserve += ecoule;
            const bool* touches = SDL_GetKeyboardState(nullptr);
            const int dx = (touches[SDL_SCANCODE_D] || touches[SDL_SCANCODE_RIGHT])
                           - (touches[SDL_SCANCODE_A] || touches[SDL_SCANCODE_LEFT]);
            const int dy = (touches[SDL_SCANCODE_S] || touches[SDL_SCANCODE_DOWN])
                           - (touches[SDL_SCANCODE_W] || touches[SDL_SCANCODE_UP]);
            const bool tirContinu = touches[SDL_SCANCODE_SPACE];

            camera += jeu.vitesseDefilementCourante() * ecoule;
            while (reserve >= pas) {
                jeu.avancer(pas, dx, dy, tirContinu);
                reserve -= pas;
            }
            audio.traiter(jeu.audio);
        }
        else {
            reserve = 0.0;
        }

        const Uint64 debutRendu = SDL_GetTicksNS();
        if (!dessiner(rendu, jeu, imageMissile, imageJoueur, imagesEnnemis,
                      imageMissileEnnemi, imageMissileBoss, plans, camera, ui, res,
                      msRendu, musique.estEnPause())) {
            SDL_Log("Affichage : %s", SDL_GetError());
            sortie = 1;
            break;
        }
        msRendu = (SDL_GetTicksNS() - debutRendu) / 1.0e6;
        SDL_Delay(8);
    }

    musique.liberer();
    audio.detruire();
    SDL_DestroyTexture(imageMissile);
    SDL_DestroyTexture(imageMissileEnnemi);
    SDL_DestroyTexture(imageMissileBoss);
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