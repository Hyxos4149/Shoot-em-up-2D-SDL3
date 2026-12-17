#include "Musique.h"
#include <windows.h>
#include <SDL3/SDL.h>

#pragma comment(lib, "winmm.lib")

bool Musique::initialiser(const std::string& dossierAssets) {
    for (int i = 0; i < nombrePistes; ++i)
        chemins[i] = dossierAssets + "musique/" + std::to_string(i + 1) + ".mp3";
    active = true;
    return true;
}

void Musique::demarrer() {
    if (!active) return;
    index = 0;
    enPause = false;
    jouerPiste(index);
}

void Musique::jouerPiste(int numero) {
    mciSendStringA("close mus", nullptr, 0, nullptr);
    const std::string commande = "open \"" + chemins[numero] + "\" type mpegvideo alias mus";
    if (mciSendStringA(commande.c_str(), nullptr, 0, nullptr) != 0) {
        SDL_Log("Impossible d'ouvrir %s", chemins[numero].c_str());
        enCours = false;
        return;
    }
    mciSendStringA("play mus", nullptr, 0, nullptr);
    enCours = true;
}

void Musique::basculerPause() {
    if (!active || !enCours) return;
    if (enPause) mciSendStringA("resume mus", nullptr, 0, nullptr);
    else         mciSendStringA("pause mus", nullptr, 0, nullptr);
    enPause = !enPause;
}

void Musique::mettreAJour() {
    if (!active || !enCours || enPause) return;
    char etat[32] = {};
    mciSendStringA("status mus mode", etat, sizeof(etat), nullptr);
    if (std::string(etat) == "stopped") pisteSuivante();
}

void Musique::pisteSuivante() {
    index = (index + 1) % nombrePistes;   // 1 -> 2 -> ... -> 10 -> 1
    jouerPiste(index);
}

void Musique::liberer() {
    mciSendStringA("close mus", nullptr, 0, nullptr);
    enCours = false;
    active = false;
}