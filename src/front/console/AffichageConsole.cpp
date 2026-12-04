#include "AffichageConsole.h"

#include <chrono>
#include <iostream>
#include <thread>

#include "Grille.h"
#include "Simulation.h"

AffichageConsole::AffichageConsole(int delaiMs) : delaiMs(delaiMs) {}

void AffichageConsole::lancer(Simulation& simulation) {
    const std::chrono::milliseconds delai(delaiMs);

    afficherEnTete(simulation);
    afficherGrille(simulation.grille());

    while (simulation.etat() == Simulation::Etat::EnCours) {
        std::this_thread::sleep_for(delai);
        simulation.avancer();
        
        afficherEnTete(simulation);
        afficherGrille(simulation.grille());
    }

    afficherFin(simulation);
}

void AffichageConsole::afficherEnTete(const Simulation& simulation) {
    std::cout << "\x1B[2J\x1B[H";
    std::cout << "Generation " << simulation.generation()
              << " / " << simulation.limite()
              << (simulation.grille().estTorique() ? " [Torique]" : " [Bornee]")
              << '\n';
};

void AffichageConsole::afficherGrille(const Grille& grille) {
    const char* fondVivant   = "\x1b[102m"; // Vert clair
    const char* fondMort     = "\x1b[100m"; // Gris foncé
    const char* fondObstacle = "\x1b[101m"; // Rouge clair

    for (int ligne = 0; ligne < grille.getHauteur(); ligne++) {
        for (int colonne = 0; colonne < grille.getLargeur(); colonne++) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            const char* couleur = cellule.estVivante() ? fondVivant : fondMort;
            if (cellule.estObstacle()) {
                couleur = fondObstacle;
            }
            std::cout << couleur << "  ";
        }
        std::cout << "\x1b[0m\n";
    }

    std::cout << std::flush;
}

void AffichageConsole::afficherFin(const Simulation& simulation) {
    std::cout << "\nSimulation terminee : ";
    if (simulation.etat() == Simulation::Etat::Stable) {
        std::cout << "Grille stable atteinte.\n";
    } else {
        std::cout << "Limite de generations atteinte.\n";
    }
}