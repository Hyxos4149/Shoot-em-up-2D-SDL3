#pragma once
#include "materiau.hpp"
#include <memory>

struct Point { double x, y; };
struct Disque { Point centre; double rayon; };
struct Missile {
    Point centre{225, 670};
    Point vitesse{0, 0};
    double rayon = 10;
};
struct Hero { Disque disque; int pv;};
enum class Contact { Aucun, planete, Absorption, Sortie };

class Piste {
public:
    explicit Piste(double largeur = 800, double hauteur = 600);
    void changerMateriau();
    const char* nomMurDroit() const { return droite->nom(); }
    Contact avancer(Missile& m, double duree, const Disque* cible = nullptr) const;
private:
    double largeur, hauteur;
    Elastique bord;
    unsigned choix = 0;
    std::unique_ptr<Materiau> droite;
};
