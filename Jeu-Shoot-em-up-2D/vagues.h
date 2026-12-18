#pragma once
#include "enemy.h"
#include <string>
#include <vector>

// Format : enemyType <spawnDelay> <x> <y> <pv> <sprite>
struct Apparition {
    TypeEnnemi type = TypeEnnemi::Asteroide;
    double delai = 0.0; // secondes après le début de la vague
    Point position{};   // coordonnées d'apparition (x, y) en pixels
    int pv = 1;
    int sprite = 0;
};

struct Vague {
    std::vector<Apparition> apparitions;
};

bool chargerVague(const std::string& chemin, Vague& vague, std::string& erreur);
bool chargerVagues(const std::string& dossier, std::vector<Vague>& vagues, std::string& erreur);