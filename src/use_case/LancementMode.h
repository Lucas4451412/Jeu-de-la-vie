#pragma once

#include <memory>
#include <string>
#include "Grille.h"

class Affichage;
class FabriqueAffichage;
class RegleEvolution;

enum class SourceGrille {
    Fichier,
    Aleatoire,
    Vide
};

// Regroupe la configuration d'une partie
struct ParametresSimulation {
    bool ouvrirMenu = false;
    std::string mode = "tous";
    SourceGrille sourceGrille = SourceGrille::Fichier;

    // Utilisé si sourceGrille == SourceGrille::Fichier
    std::string fichierGrille = "grilles/pulsar.txt";

    // Utilisé si sourceGrille == SourceGrille::Aleatoire ou Vide
    int largeur = 20;
    int hauteur = 20;
    double densiteVivantes = 0.30;
    double densiteObstacles = 0.0;

    std::string nomRegle = "conway";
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
    int executer(int argc, char* argv[], const FabriqueAffichage& fabrique);

    void lancerAvecAffichage(Affichage& affichage, const ParametresSimulation& params, const std::string& suffixeSauvegarde = "");

private:
    static Grille preparerGrille(const ParametresSimulation& params);
    static std::unique_ptr<RegleEvolution> preparerRegle(const std::string& nomRegle);
    static ParametresSimulation lireOptions(int argc, char* argv[]);
    static int lireEntierPositif(const std::string& texte, const std::string& nomParametre, bool autoriserZero = false);
    static double lireDensite(const std::string& texte);
    static void afficherAide();
};
