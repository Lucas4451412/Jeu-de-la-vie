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
    
    Grille grille(largeur, hauteur);

    for (int ligne = 0; ligne < hauteur; ligne++) {
        for (int colonne = 0; colonne < largeur; colonne++) {
            int valeur;

            if (!(fichier >> valeur)) {
                if (fichier.eof()) {
                    // Fin du fichier avant d'avoir rempli la grille
                    if (colonne == 0) {
                        throw std::runtime_error("Erreur: grille de depart. Le nombre de lignes ne correspond pas au nombre attendu");
                    }
                    else {
                        throw std::runtime_error("Erreur: grille de depart. Cellule(s) manquante(s), le nombre de cellules ne correspond pas au nombre attendu");
                    }
                }

                throw std::runtime_error(
                    "Erreur: grille de depart. Valeur de cellule illisible : ligne " +
                    std::to_string(ligne + 1) +
                    ", colonne " + std::to_string(colonne + 1) + "."
                );
            }

            if (valeur < 0 || valeur > 3) {
                throw std::runtime_error(
                    "Erreur: grille de depart. Valeur de cellule invalide (" + std::to_string(valeur) +
                    ") : ligne " + std::to_string(ligne + 1) +
                    ", colonne " + std::to_string(colonne + 1) + "."
                );
            }

            const bool vivante = (valeur == 1 || valeur == 3);
            const bool obstacle = (valeur == 2 || valeur == 3);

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
