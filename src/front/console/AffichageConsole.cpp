#include "AffichageConsole.h"

#include <chrono>
#include <iostream>
#include <thread>
#include <utility>

#include "LectureFichier.h"
#include "Simulation.h"

AffichageConsole::AffichageConsole(std::string fichierSauvegarde, int delaiMs)
    : fichierSauvegarde(std::move(fichierSauvegarde)), delaiMs(delaiMs) {}

void AffichageConsole::lancer(Simulation& simulation) {
    const std::chrono::milliseconds delai(delaiMs);

    // Conserve le comportement historique du mode console : bords opposés reliés par défaut.
    if (!simulation.grille().estTorique()) {
        simulation.basculerModeTorique();
    }

    while (simulation.etat() == Simulation::Etat::EnCours) {
        std::this_thread::sleep_for(delai);
        simulation.avancer();

        if (!fichierSauvegarde.empty()) {
            ecrireGrille(fichierSauvegarde, simulation.grille());
        }

        // Efface le terminal et replace le curseur en haut à gauche.
        std::cout << "\x1B[2J\x1B[H";
        std::cout << "Generation " << simulation.generation() << '\n';
        afficherGrille(simulation.grille());
    }
}