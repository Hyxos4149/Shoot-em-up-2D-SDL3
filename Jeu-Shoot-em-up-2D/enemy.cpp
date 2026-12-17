#include "enemy.h"
#include <algorithm>
#include <cmath>
#include <random>

namespace {

int choisirSpriteMissile() {
    static std::mt19937 gen{ std::random_device{}() };
    static std::uniform_int_distribution<int> chance(1, 100);
    static std::uniform_int_distribution<int> normal(0, 2);

    if (chance(gen) <= 5) return 3; // 5 % de chance pour le 4e sprite (à l'endroit)
    return normal(gen);             // sinon 0, 1 ou 2 (retournés)
}

} // namespace

void Enemy::avancer(double secondes, double largeurEcran) {
    tempsVie += secondes;
    tempsFlash = std::max(0.0, tempsFlash - secondes);
    const double vitesseY = config().vitesseY;

    switch (type) {
    case TypeEnnemi::Asteroide:
        corps.centre.y += vitesseY * secondes;
        break;

    case TypeEnnemi::Etoile:
        corps.centre.y += vitesseY * secondes;
        corps.centre.x = std::clamp(
            xInitial + 70.0 * std::sin(tempsVie * 2.6),
            corps.rayon, largeurEcran - corps.rayon
            );
        break;

    case TypeEnnemi::Planete:
        corps.centre.y += vitesseY * secondes;
        break;

    case TypeEnnemi::TrouNoir: {
        if (corps.centre.y < 140.0) {
            corps.centre.y = std::min(140.0, corps.centre.y + vitesseY * secondes);
        }
        const double vitesseX = secondePhase ? 1.5 : 0.9;
        corps.centre.x = std::clamp(
            xInitial + 110.0 * std::sin(tempsVie * vitesseX),
            corps.rayon + 10.0, largeurEcran - corps.rayon - 10.0
            );
        break;
    }
    }
}

bool Enemy::mettreAJourTir(double secondes, std::vector<Missile>& missilesEnnemis) {
    const ConfigEnnemi& cfg = config();
    if (cfg.cadenceTir <= 0.0) {
        tempsCharge = 0.0;
        return false;
    }

    const double yMin = (type == TypeEnnemi::TrouNoir) ? 80.0 : 0.0;
    if (corps.centre.y < yMin || corps.centre.y > 620.0) {
        tempsCharge = 0.0;
        return false;
    }

    cooldownTir -= secondes;
    const double dureeAlerte = (type == TypeEnnemi::TrouNoir) ? 0.5 : 0.35;
    tempsCharge = (cooldownTir > 0.0 && cooldownTir <= dureeAlerte) ? cooldownTir : 0.0;

    if (cooldownTir > 0.0) return false;

    const double yDepart = corps.centre.y + corps.rayon * 0.6;

    if (type == TypeEnnemi::TrouNoir) {
        const double vitesse = secondePhase ? cfg.vitesseMissile * 1.25 : cfg.vitesseMissile;
        const Point dirBas{ 0.0, vitesse };

        if (!secondePhase) {
            missilesEnnemis.emplace_back(Point{ corps.centre.x - 28.0, yDepart }, dirBas, cfg.rayonMissile, choisirSpriteMissile(), true);
            missilesEnnemis.emplace_back(Point{ corps.centre.x + 28.0, yDepart }, dirBas, cfg.rayonMissile, choisirSpriteMissile(), true);
            cooldownTir = cfg.cadenceTir;
        }
        else {
            missilesEnnemis.emplace_back(Point{ corps.centre.x - 46.0, yDepart }, dirBas, cfg.rayonMissile, choisirSpriteMissile(), true);
            missilesEnnemis.emplace_back(Point{ corps.centre.x,        yDepart }, dirBas, cfg.rayonMissile, choisirSpriteMissile(), true);
            missilesEnnemis.emplace_back(Point{ corps.centre.x + 46.0, yDepart }, dirBas, cfg.rayonMissile, choisirSpriteMissile(), true);
            cooldownTir = cfg.cadenceTir * 0.72;
        }
        return true;
    }

    missilesEnnemis.emplace_back(
        Point{ corps.centre.x, yDepart },
        Point{ 0.0, cfg.vitesseMissile },
        cfg.rayonMissile,
        choisirSpriteMissile(),
        false
        );
    cooldownTir = cfg.cadenceTir;
    return true;
}

void Enemy::subirDegats(int degats) {
    if (pv <= 0) return;
    pv -= degats;
    tempsFlash = 0.10;
    if (pv <= 0 && type == TypeEnnemi::TrouNoir && !secondePhase) {
        secondePhase = true;
        sprite += 1;
        pv = std::max(1, pvInitiaux * 2);
        cooldownTir = 0.8;
    }
}

bool Enemy::estSortiBas(double hauteurEcran) const {
    return corps.centre.y - corps.rayon > hauteurEcran;
}

const ConfigEnnemi& Enemy::config() const {
    return configPourType(type);
}