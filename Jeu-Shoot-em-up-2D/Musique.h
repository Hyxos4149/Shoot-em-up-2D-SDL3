#pragma once
#include <string>
#include <array>

class Musique {
public:
    static constexpr int nombrePistes = 10;

    bool initialiser(const std::string& dossierAssets); // dossierAssets + "musique/1.mp3" ... "10.mp3"
    void demarrer();                                    // lance la piste 1
    void basculerPause();                               // pause / reprise
    void mettreAJour();                                 // à appeler dans la boucle : passe à la piste suivante
    bool estEnPause() const { return enPause; }
    void liberer();

private:
    void jouerPiste(int numero);
    void pisteSuivante();

    std::array<std::string, nombrePistes> chemins{};
    int index = 0;
    bool enPause = false;
    bool active = false;
    bool enCours = false;
};