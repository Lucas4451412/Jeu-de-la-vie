#pragma once

#include <string>
#include "Grille.h"

class Affichage;

enum class SourceGrille {
    Fichier,
    Aleatoire,
    Vide
};

// Regroupe la configuration d'une partie
struct ParametresSimulation {
    std::string mode = "tous";
    SourceGrille sourceGrille = SourceGrille::Fichier;

    // Utilisé si sourceGrille == SourceGrille::Fichier
    std::string fichierGrille = "grilles/grille.txt";

    // Utilisé si sourceGrille == SourceGrille::Aleatoire ou Vide
    int largeur = 20;
    int hauteur = 20;
    double densiteVivantes = 0.30;
    double densiteObstacles = 0.0;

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
    static Grille preparerGrille(const ParametresSimulation& params);
    static ParametresSimulation lireOptions(int argc, char* argv[]);
    static int lireEntierPositif(const std::string& texte, const std::string& nomParametre, bool autoriserZero = false);
    static double lireDensite(const std::string& texte);
    static void afficherAide();
};
