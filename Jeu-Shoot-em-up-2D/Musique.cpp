#include "Musique.h"
#include <SDL3/SDL.h>

#ifdef _WIN32
#include <windows.h>
#pragma comment(lib, "winmm.lib")
#else
#include <fcntl.h>
#include <fstream>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

pid_t pidMusique = -1;

void arreterProcessus() {
    if (pidMusique > 0) {
        kill(pidMusique, SIGCONT); // débloque le processus s'il était en pause
        kill(pidMusique, SIGTERM);
        waitpid(pidMusique, nullptr, 0);
        pidMusique = -1;
    }
}

} // namespace
#endif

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
#ifdef _WIN32
    mciSendStringA("close mus", nullptr, 0, nullptr);
    const std::string commande = "open \"" + chemins[numero] + "\" type mpegvideo alias mus";
    if (mciSendStringA(commande.c_str(), nullptr, 0, nullptr) != 0) {
        SDL_Log("Impossible d'ouvrir %s", chemins[numero].c_str());
        enCours = false;
        return;
    }
    mciSendStringA("play mus", nullptr, 0, nullptr);
    enCours = true;
#else
    arreterProcessus();

    if (!std::ifstream(chemins[numero]).good()) {
        SDL_Log("Impossible d'ouvrir %s", chemins[numero].c_str());
        enCours = false;
        return;
    }

    const pid_t enfant = fork();
    if (enfant < 0) {
        SDL_Log("Musique : echec fork()");
        enCours = false;
        return;
    }

    if (enfant == 0) {
        // Coupe la musique automatiquement si le jeu quitte ou plante
        prctl(PR_SET_PDEATHSIG, SIGTERM);
        if (getppid() == 1) _exit(0);

        const int devnull = open("/dev/null", O_RDWR);
        if (devnull >= 0) {
            dup2(devnull, STDIN_FILENO);
            dup2(devnull, STDOUT_FILENO);
            dup2(devnull, STDERR_FILENO);
            if (devnull > 2) close(devnull);
        }

        const char* fichier = chemins[numero].c_str();
        execlp("ffplay", "ffplay", "-nodisp", "-autoexit", "-loglevel", "quiet", fichier, static_cast<char*>(nullptr));
        execlp("mpv",    "mpv",    "--no-video", "--really-quiet", fichier, static_cast<char*>(nullptr));
        execlp("mpg123", "mpg123", "-q", fichier, static_cast<char*>(nullptr));
        _exit(127);
    }

    pidMusique = enfant;
    enCours = true;
#endif
}

void Musique::basculerPause() {
    if (!active || !enCours) return;
#ifdef _WIN32
    if (enPause) mciSendStringA("resume mus", nullptr, 0, nullptr);
    else         mciSendStringA("pause mus", nullptr, 0, nullptr);
#else
    if (pidMusique > 0) {
        kill(pidMusique, enPause ? SIGCONT : SIGSTOP);
    }
#endif
    enPause = !enPause;
}

void Musique::mettreAJour() {
    if (!active || !enCours || enPause) return;
#ifdef _WIN32
    char etat[32] = {};
    mciSendStringA("status mus mode", etat, sizeof(etat), nullptr);
    if (std::string(etat) == "stopped") pisteSuivante();
#else
    if (pidMusique <= 0) return;
    int statut = 0;
    const pid_t fini = waitpid(pidMusique, &statut, WNOHANG);
    if (fini == pidMusique) {
        pidMusique = -1;
        if (WIFEXITED(statut) && WEXITSTATUS(statut) == 0) {
            pisteSuivante();
        }
        else {
            if (WIFEXITED(statut) && WEXITSTATUS(statut) == 127) {
                SDL_Log("Aucun lecteur MP3 trouve : installez ffmpeg, mpv ou mpg123");
            }
            enCours = false;
        }
    }
#endif
}

void Musique::pisteSuivante() {
    index = (index + 1) % nombrePistes;
    jouerPiste(index);
}

void Musique::liberer() {
#ifdef _WIN32
    mciSendStringA("close mus", nullptr, 0, nullptr);
#else
    arreterProcessus();
#endif
    enCours = false;
    active = false;
}