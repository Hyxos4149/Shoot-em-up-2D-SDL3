#pragma once

struct Point {
    double x = 0;
    double y = 0;
};

struct Disque {
    Point centre{ 0, 0 };
    double rayon = 0;
};

class Entity {
public:
    Disque corps{};

    Entity() = default;
    Entity(Point centre, double rayon) : corps{ centre, rayon } {}
    virtual ~Entity() = default;

    bool touche(const Entity& autre) const;
    bool horsEcran(double largeur, double hauteur) const;
};

class Missile : public Entity {
public:
    Point vitesse{ 0, 0 };
    int sprite = 0;       // 0, 1, 2 (normaux, à l'envers) ou 3 (rare, à l'endroit)
    bool estBoss = false;

    Missile() = default;
    Missile(Point centre, Point vitesse, double rayon, int sprite = 0, bool estBoss = false)
        : Entity(centre, rayon), vitesse(vitesse), sprite(sprite), estBoss(estBoss) {}

    void avancer(double secondes);
};