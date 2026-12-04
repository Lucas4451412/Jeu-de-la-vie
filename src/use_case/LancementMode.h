#pragma once

#include <string>

class Affichage;

// Regroupe la configuration d'une partie
struct ParametresSimulation {
    std::string mode = "tous";
    std::string fichierGrille = "grilles/grille.txt";
    int limiteIterations = 500;
    bool torique = false;
    bool sauvegarderIterations = true;
    bool aide = false;
};

// Prépare les objets du jeu et lance les modes demandés.
class LancerJeu {
public:
    static constexpr int limiteParDefaut = 500;

    // Gère les erreurs de lancement et renvoie le code de sortie de l'application.
    int executer(int argc, char* argv[]);
    void lancerAvecAffichage(Affichage& affichage, const ParametresSimulation& params, const std::string& suffixeSauvegarde = "");

private:
    static ParametresSimulation lireOptions(int argc, char* argv[]);
    static int lireLimiteIterations(const std::string& texte);
    static void afficherAide();
};
