#pragma once
#include <stdexcept>
#include <vector>
#include "Cellule.h"

// Indique que la classe RegleEvolution existe.
class RegleEvolution;

// Représente la grille du Jeu de la vie.
class Grille {
private:
    bool torique = false; // Définition de la grille torique à false car pas utile au début
    int largeur; // Nombre de colonnes.
    int hauteur; // Nombre de lignes.

    // Tableau de cellules accessible avec cellules[ligne][colonne].
    std::vector<std::vector<Cellule>> cellules;

    // Compte les voisines vivantes autour de la cellule.
    int compterVoisinsVivants(int ligne, int colonne) const;

public:
    // Crée par défaut une grille d'une seule case.
    Grille();

    // Crée une grille de h lignes et l colonnes.
    Grille(int l, int h);
    
    // En mode torique, chaque bord rejoint le bord opposé lors du calcul des voisines.
    void activerModeTorique(bool actif = true);
    bool estTorique() const;

    int getLargeur() const;
    int getHauteur() const;

    // Vérifie que la ligne et la colonne sont dans la grille.
    // Les indices commencent à zéro, avec la ligne en premier.
    bool positionValide(int ligne, int colonne) const;

    // Donne accès à une cellule en lecture seule.
    // La référence désigne la case dans la grille sans en faire une copie.
    const Cellule& getCellule(int ligne, int colonne) const;

    // Change l'état d'une cellule modifiable et indique si l'opération réussit.
    bool definirEtatCellule(int ligne, int colonne, EtatCellule* nouvelEtat);
    // Choisit l'un des deux états partagés à partir d'un booléen.
    bool definirVie(int ligne, int colonne, bool vivante);

    // Fige ou libère une cellule en conservant son état vivant ou mort.
    bool definirObstacle(int ligne, int colonne, bool obstacle);

    // Applique la règle et indique si au moins une cellule a changé d'état.
    // Les résultats sont calculés à partir de l'ancienne génération avant toute mise à jour.
    bool evoluer(const RegleEvolution& regle);
};
