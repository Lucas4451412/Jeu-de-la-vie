#pragma once

#include <vector>
#include "Grille.h"
#include "Motif.h"

class ObservateurSimulation;
class RegleEvolution;

// Pilote la progression du jeu et délègue le calcul des cellules à la grille.
class Simulation {
public:
    // L'état indique si la simulation peut encore avancer ou pourquoi elle s'est arrêtée.
    enum class Etat { EnCours, Stable, LimiteAtteinte };
 
    Simulation(Grille grille, const RegleEvolution& regle, int limite);

    void ajouterObservateur(ObservateurSimulation& observateur);
    
    void avancer();
    void redemarrer();
    // Donne accès à la grille courante pour l'affichage sans la copier.
    const Grille& grille() const;
    const RegleEvolution& regleActive() const;
    int generation() const;
    int limite() const;
    Etat etat() const;

    bool basculerCellule(int ligne, int colonne);
    bool basculerObstacle(int ligne, int colonne);
    void basculerModeTorique();
    // La case donnée désigne le coin supérieur gauche du motif.
    bool placerMotif(const Motif& motif, int ligne, int colonne);

private:
    void reactiverSiPossible();
    void notifierObservateurs() const;

    // Le redémarrage repart de la grille initiale. Les commandes agissent sur la grille courante.
    Grille grilleInitiale;
    Grille grilleCourante;
    // La règle est fournie par l'appelant et doit rester en vie pendant la simulation.
    const RegleEvolution& regle;
    const int limiteGenerations;
    int nombreGenerations = 0;
    Etat etatCourant = Etat::EnCours;
    std::vector<ObservateurSimulation*> observateurs;
};
