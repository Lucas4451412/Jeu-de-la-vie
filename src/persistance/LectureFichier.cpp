#include "LectureFichier.h"

#include <fstream>
//#include <iostream>
#include <stdexcept>

Grille lireGrille(const std::string& nomFichier) {
    std::ifstream fichier(nomFichier);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier " + nomFichier);
    }

    // Le fichier indique le nombre de lignes, puis le nombre de colonnes.
    int hauteur;
    int largeur;

    if (!(fichier >> hauteur >> largeur) || hauteur <= 0 || largeur <= 0) {
        throw std::runtime_error("Les dimensions de la grille sont invalides.");
    }

    // Le constructeur attend la largeur, puis la hauteur.
    Grille grille(largeur, hauteur);

    // Les cellules gardent cette adresse après la fin de la fonction.
    //static EtatVivante etatVivant;

    for (int ligne = 0; ligne < hauteur; ligne++) {
        for (int colonne = 0; colonne < largeur; colonne++) {
            int valeur;

            if (!(fichier >> valeur) || (valeur < 0 && valeur > 3)) {
                throw std::runtime_error("Il manque une case ou sa valeur est invalide.");
            }

            // 0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant.
            const bool vivante = (valeur == 1 || valeur == 3);
            const bool obstacle = (valeur == 2 || valeur == 3);

            // Toutes les cellules sont mortes à la création de la grille.
            // Un 1 dans le fichier rend vivante la cellule correspondante.
            if (vivante) {
                grille.definirVie(ligne, colonne, true);
            }
            if (obstacle) {
                grille.definirObstacle(ligne, colonne, true);
            }
        }
    }

    return grille;
}

void ecrireGrille(const std::string& nomFichier, const Grille& grille) {
    // Ouvre le fichier en remplaçant son ancien contenu.
    std::ofstream fichier(nomFichier, std::ios::trunc);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier en ecriture : " + nomFichier);
    }

    // Écrit les dimensions dans l'ordre attendu par lireGrille().
    fichier << grille.getHauteur() << ' ' << grille.getLargeur() << '\n';

    // Écrit un 0 ou un 1 par cellule, avec des espaces entre les valeurs.
    for (int ligne = 0; ligne < grille.getHauteur(); ligne++) {
        for (int colonne = 0; colonne < grille.getLargeur(); colonne++) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            int code = cellule.estVivante() ? 1 : 0; // Vivant = 1 ; Mort = 0
            if (cellule.estObstacle()) {
                code += 2; // Obstacle (Vivant = 3 ; Mort = 2)
            }
            fichier << code << ' ';
        }
        fichier << '\n';
    }

    fichier.close();
    if (!fichier) {
        throw std::runtime_error("Impossible d'enregistrer la grille : " + nomFichier);
    }
}
