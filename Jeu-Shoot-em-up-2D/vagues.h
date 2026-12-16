#pragma once
#include "enemy.h"
#include <string>
#include <vector>

// Une ligne d'un fichier de vague : quand et où un ennemi apparaît
struct Apparition {
    TypeEnnemi type;
    double delai;     // secondes après le début de la vague
    Point position;
    double vitesseY;  // vitesse de descente en px/s
    int pv;
    int sprite;
};

struct Vague {
    std::vector<Apparition> apparitions;
};

bool chargerVague(const std::string& chemin, Vague& vague, std::string& erreur);
bool chargerVagues(const std::string& dossier, std::vector<Vague>& vagues, std::string& erreur);