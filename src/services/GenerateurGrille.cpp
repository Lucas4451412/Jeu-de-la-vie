#include "GenerateurGrille.h"

#include <random>
#include <stdexcept>

Grille GenerateurGrille::creerVide(int largeur, int hauteur) {
    // Le constructeur de Grille valide déjà que largeur > 0 et hauteur > 0.
    return Grille(largeur, hauteur);
}

Grille GenerateurGrille::creerAleatoire(int largeur, int hauteur,
                                        double densiteVivantes,
                                        double densiteObstacles,
                                        std::optional<unsigned int> graine) {
    if (densiteVivantes < 0.0 || densiteVivantes > 1.0 ||
        densiteObstacles < 0.0 || densiteObstacles > 1.0) {
        throw std::invalid_argument("Les densités doivent être comprises entre 0.0 et 1.0.");
    }

    Grille grille(largeur, hauteur);

    const unsigned int seedEffective = graine.value_or(std::random_device{}());
    std::mt19937 moteur(seedEffective);
    std::bernoulli_distribution distVivante(densiteVivantes);
    std::bernoulli_distribution distObstacle(densiteObstacles);

    for (int ligne = 0; ligne < hauteur; ligne++) {
        for (int colonne = 0; colonne < largeur; colonne++) {
            if (distVivante(moteur)) {
                grille.definirVie(ligne, colonne, true);
            }
            if (densiteObstacles > 0.0 && distObstacle(moteur)) {
                grille.definirObstacle(ligne, colonne, true);
            }
        }
    }

    return grille;
}