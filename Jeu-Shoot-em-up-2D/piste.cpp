#include "piste.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
    constexpr double infini = std::numeric_limits<double>::infinity();

    double tempsMur(double x, double v, double minimum, double maximum) {
        if (v == 0) return infini;
        const double contact = v > 0 ? maximum : minimum;
        return std::max(0.0, (contact - x) / v);
    }

    // Intersection du trajet du centre avec la cible agrandie du rayon du palet.
    double tempsCible(const Missile& p, const Disque& cible) {
        const double dx = p.centre.x - cible.centre.x;
        const double dy = p.centre.y - cible.centre.y;
        const double rayon = p.rayon + cible.rayon;
        const double c = dx * dx + dy * dy - rayon * rayon;
        if (c <= 0) return 0;
        const double b = dx * p.vitesse.x + dy * p.vitesse.y;
        if (b >= 0) return infini;
        const double a = p.vitesse.x * p.vitesse.x + p.vitesse.y * p.vitesse.y;
        const double delta = b * b - a * c;
        if (delta < 0) return infini;
        return c / (-b + std::sqrt(delta));
    }
}

Piste::Piste(double l, double h)
    : largeur(l), hauteur(h), droite(std::make_unique<Amortissant>()) {}

void Piste::changerMateriau() {
    choix = (choix + 1) % 3;
    switch (choix) {
    case 0: droite = std::make_unique<Amortissant>(); break;
    case 1: droite = std::make_unique<Absorbant>(); break;
    case 2: droite = std::make_unique<Elastique>(); break;
    }
}

Contact Piste::avancer(Missile& p, double duree, const Disque* cible) const {
    // Temps avant de toucher la planete (infini s'il n'y a pas de cible)
    const double prise = cible ? tempsCible(p, *cible) : infini;
    const double trajet = std::min(prise, duree);

    // Le missile avance en ligne droite
    p.centre.x += p.vitesse.x * trajet;
    p.centre.y += p.vitesse.y * trajet;

    if (trajet == prise) return Contact::planete;

    // Le missile est sorti quand il est entièrement hors de l'écran
    const bool dehors = p.centre.x + p.rayon < 0 || p.centre.x - p.rayon > largeur
                        || p.centre.y + p.rayon < 0 || p.centre.y - p.rayon > hauteur;
    return dehors ? Contact::Sortie : Contact::Aucun;
}
