#pragma once
#include "piste.hpp"
#include <string>
#include <vector>
#include <cstddef>

enum class TypeEnnemi { Asteroide,  Planete, Etoile,  TrouNoir };
constexpr std::size_t nombreTypes = 4;   // nombre de valeurs de TypeEnnemi
constexpr double rayonEnnemies = 24;   // rayon d'une planète en pixels

// Une ligne "ennemi" du fichier : quand et où il apparaît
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

// Un ennemi présent à l'écran
struct Ennemi {
    Disque corps;
    double vitesseY;
    int pv;
    TypeEnnemi type;
    int sprite;
};

/// Lit UN fichier de vague. Renvoie false et remplit "erreur" si le fichier est invalide.
bool chargerVague(const std::string& chemin, Vague& vague, std::string& erreur);

// Lit vague1.txt, vague2.txt, ... dans le dossier donné, jusqu'au premier numéro manquant.
bool chargerVagues(const std::string& dossier, std::vector<Vague>& vagues, std::string& erreur);