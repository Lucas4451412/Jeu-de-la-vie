#pragma once

#include "Grille.h"

class RegleEvolution;

class Simulation {
public:
    enum class Etat { EnCours, Stable, LimiteAtteinte };
    enum class Motif { Planeur, Clignotant, Bloc };

    Simulation(Grille grille, const RegleEvolution& regle, int limite,
               unsigned int nombreTravailleurs = 1);

    void avancer();
    void redemarrer();
    const Grille& grille() const;
    int generation() const;
    int limite() const;
    Etat etat() const;

    bool basculerCellule(int ligne, int colonne);
    bool basculerObstacle(int ligne, int colonne);
    void basculerModeTorique();
    bool placerMotif(Motif motif, int ligne, int colonne);

private:
    void reactiverSiPossible();

    Grille grilleInitiale;
    Grille grilleCourante;
    const RegleEvolution& regle;
    const int limiteGenerations;
    const unsigned int nombreTravailleurs;
    int nombreGenerations = 0;
    Etat etatCourant = Etat::EnCours;
};
