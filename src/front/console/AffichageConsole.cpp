#include "AffichageConsole.h"

#include <chrono>
#include <iostream>
#include <optional>
#include <thread>

#include "Grille.h"
#include "SauvegardeSimulation.h"
#include "Simulation.h"

AffichageConsole::AffichageConsole(int delaiMs, bool sauvegarder)
    : delaiMs(delaiMs), sauvegarder(sauvegarder) {}

void AffichageConsole::lancer(Simulation& simulation) {
    const std::chrono::milliseconds delai(delaiMs);

    std::optional<SauvegardeSimulation> enregistreur;
    if (sauvegarder) {
        enregistreur.emplace("console");
    }

    auto afficherEtSauvegarder = [&]() {
        if (enregistreur) {
            enregistreur->enregistrer(simulation);
        }
        std::cout << "\x1B[2J\x1B[H";
        std::cout << "Generation " << simulation.generation()
                  << " / " << simulation.limite()
                  << (simulation.grille().estTorique() ? " [Torique]" : " [Bornee]")
                  << '\n';
        afficherGrille(simulation.grille());
    };

    // Affiche et enregistre l'état initial (génération 0).
    afficherEtSauvegarder();

    while (simulation.etat() == Simulation::Etat::EnCours) {
        std::this_thread::sleep_for(delai);
        simulation.avancer();
        afficherEtSauvegarder();
    }

    std::cout << "\nSimulation terminee : ";
    if (simulation.etat() == Simulation::Etat::Stable) {
        std::cout << "grille stable atteinte.\n";
    } else {
        std::cout << "limite de generations atteinte.\n";
    }
    if (enregistreur) {
        std::cout << "Iterations enregistrees dans : " << enregistreur->dossierSortie().string() << '\n';
    }
}

void AffichageConsole::afficherGrille(const Grille& grille) {
    const char* fondVivant   = "\x1b[102m"; // Vert clair
    const char* fondMort     = "\x1b[100m"; // Gris foncé
    const char* fondObstacle = "\x1b[101m"; // Rouge clair pour distinguer les obstacles

    for (int ligne = 0; ligne < grille.getHauteur(); ++ligne) {
        for (int colonne = 0; colonne < grille.getLargeur(); ++colonne) {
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