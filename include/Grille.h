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
    
    void activerModeTorique(bool actif = true);
    bool estTorique() const;

    int getlargeur() const;
    int gethauteur() const;

    // Vérifie que la ligne et la colonne sont dans la grille.
    bool positionValide(int ligne, int colonne) const;

    // Donne accès à une cellule en lecture seule.
    const Cellule& getCellule(int ligne, int colonne) const;

    // Change l'état d'une cellule modifiable et indique si l'opération réussit.
    bool definirEtatCellule(int ligne, int colonne, EtatCellule* nouvelEtat);
    bool definirVie(int ligne, int colonne, bool vivante);

    // Fige ou libère une cellule en conservant son état vivant ou mort.
    bool definirObstacle(int ligne, int colonne, bool obstacle);

    // Applique la règle et indique si au moins une cellule a changé d'état.
    // Le calcul est séquentiel avec 0 ou 1 travailleur.
    // En parallèle, les états personnalisés doivent accepter les lectures simultanées.
    bool evoluer(const RegleEvolution& regle, unsigned int nombreTravailleurs = 1);
};
