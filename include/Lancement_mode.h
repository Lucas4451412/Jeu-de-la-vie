#pragma once

#include <string>

class Grille;

class LancerJeu {
public:
    int executer(int argc, char* argv[]);

    static constexpr int limiteParDefaut = 50;
    void lancerGraphique(const std::string& nomFichier, int limite = limiteParDefaut);
    void lancerConsole(const std::string& nomFichier, int limite = limiteParDefaut);

private:
    struct Options {
        std::string mode = "tous";
        std::string fichier = "Grille/grille.txt";
        int limite = limiteParDefaut;
        bool aide = false;
    };

    static Options lireOptions(int argc, char* argv[]);
    static void afficherAide();
    static unsigned int choisirNombreTravailleurs(const Grille& grille);
};
