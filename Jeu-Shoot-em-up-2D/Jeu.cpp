#include "Jeu.h"
#include <algorithm>

void Jeu::jouer() {
    if (!erreurChargement.empty() || vagues.empty()) return;
    afficherCommandes = false;
    recommencer();
    ecran = Ecran::Jeu;
}

void Jeu::pause() {
    if (ecran == Ecran::Jeu && !estEnFinDePartie()) {
        ecran = Ecran::Pause;
    }
}

void Jeu::reprendre() {
    if (ecran == Ecran::Pause) {
        ecran = Ecran::Jeu;
    }
}

void Jeu::menu() {
    recommencer();
    ecran = Ecran::Menu;
}

void Jeu::recommencer() {
    joueur = Hero{};
    missiles.clear();
    missilesEnnemis.clear();
    ennemis.clear();
    vagueCourante = 0;
    prochaine = 0;
    tempsVague = 0.0;
    phase = Phase::Pret;
    score = 0;
    audio = EvenementsAudio{};
}

void Jeu::tirer() {
    if (ecran != Ecran::Jeu || estEnFinDePartie()) return;
    if (joueur.tirer(missiles)) {
        audio.tir = true;
        phase = Phase::EnVol;
    }
}

void Jeu::espace() {
    if (ecran != Ecran::Jeu) return;
    if (estEnFinDePartie()) {
        recommencer();
        return;
    }
    tirer();
}

const Enemy* Jeu::bossActif() const {
    for (const Enemy& e : ennemis) {
        if (e.type == TypeEnnemi::TrouNoir) return &e;
    }
    return nullptr;
}

void Jeu::avancer(double secondes, int dx, int dy, bool tirContinu) {
    if (ecran != Ecran::Jeu) return;
    if (phase == Phase::Victoire || phase == Phase::Defaite || vagueCourante >= vagues.size()) return;

    // --- Joueur ---
    joueur.mettreAJour(secondes);
    joueur.deplacer(secondes, dx, dy, largeurEcran, limiteHaut, limiteBas);
    if (tirContinu) tirer();

    // --- Contact joueur / ennemis ---
    bool enContact = false;
    for (const Enemy& e : ennemis) {
        if (joueur.touche(e)) {
            enContact = true;
            break;
        }
    }
    if (joueur.mettreAJourContact(enContact)) {
        audio.degatJoueur = true;
    }
    if (joueur.estMort()) {
        missiles.clear();
        missilesEnnemis.clear();
        phase = Phase::Defaite;
        return;
    }

    // --- Apparitions de la vague en cours ---
    const std::vector<Apparition>& apparitions = vagues[vagueCourante].apparitions;
    tempsVague += secondes;
    while (prochaine < apparitions.size() && apparitions[prochaine].delai <= tempsVague) {
        const Apparition& a = apparitions[prochaine++];
        ennemis.emplace_back(a.position, a.pv, a.type, a.sprite);
    }

    // --- Déplacement et tirs des ennemis ---
    for (Enemy& e : ennemis) {
        e.avancer(secondes, largeurEcran);
        if (e.mettreAJourTir(secondes, missilesEnnemis)) {
            audio.tirEnnemi = true;
        }
    }

    // --- Missiles du joueur : déplacement, sortie d'écran, collisions ---
    for (std::size_t i = 0; i < missiles.size(); ) {
        missiles[i].avancer(secondes);
        bool detruit = missiles[i].horsEcran(largeurEcran, hauteurEcran);

        for (Enemy& e : ennemis) {
            if (detruit) break;
            if (missiles[i].touche(e)) {
                e.subirDegats(1);
                audio.impact = true;
                detruit = true;
            }
        }

        if (detruit) missiles.erase(missiles.begin() + i);
        else ++i;
    }

    // --- Score : compté une seule fois par ennemi tué (même en cas de double impact) ---
    for (const Enemy& e : ennemis) {
        if (e.estMort()) {
            score += e.config().points;
            audio.destruction = true;
        }
    }

    // --- Missiles ennemis : déplacement, sortie d'écran, collision joueur ---
    for (std::size_t i = 0; i < missilesEnnemis.size(); ) {
        missilesEnnemis[i].avancer(secondes);
        bool detruit = missilesEnnemis[i].horsEcran(largeurEcran, hauteurEcran);

        if (!detruit && missilesEnnemis[i].touche(joueur)) {
            if (joueur.subirDegats(1)) audio.degatJoueur = true;
            detruit = true;
        }

        if (detruit) missilesEnnemis.erase(missilesEnnemis.begin() + i);
        else ++i;
    }

    if (joueur.estMort()) {
        missiles.clear();
        missilesEnnemis.clear();
        phase = Phase::Defaite;
        return;
    }

    // --- Suppression des ennemis morts ou sortis par le bas ---
    ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), [](const Enemy& e) {
                      return e.estMort() || e.estSortiBas(hauteurEcran);
                  }), ennemis.end());

    // --- Vague terminée (PV et score conservés pour la suivante) ---
    if (prochaine >= apparitions.size() && ennemis.empty()) {
        missiles.clear();
        missilesEnnemis.clear();
        ++vagueCourante;
        prochaine = 0;
        tempsVague = 0.0;
        if (vagueCourante >= vagues.size()) {
            phase = Phase::Victoire;
        }
    }
}