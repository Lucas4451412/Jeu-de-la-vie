#include "Simulation.h"

#include <stdexcept>
#include <string_view>
#include <utility>

Simulation::Simulation(Grille grille, const RegleEvolution& regle, int limite,
                       unsigned int nombreTravailleurs)
    : grilleInitiale(grille), grilleCourante(std::move(grille)), regle(regle),
      limiteGenerations(limite), nombreTravailleurs(nombreTravailleurs) {
    if (limite < 0) {
        throw std::invalid_argument("Le nombre maximal de générations doit être positif ou nul.");
    }
    reactiverSiPossible();
}

void Simulation::avancer() {
    if (etatCourant != Etat::EnCours) {
        return;
    }

    const bool aChange = grilleCourante.evoluer(regle, nombreTravailleurs);
    ++nombreGenerations;
    if (!aChange) {
        etatCourant = Etat::Stable;
        return;
    }
    reactiverSiPossible();
}

void Simulation::redemarrer() {
    Grille nouvelleGrille = grilleInitiale;
    nouvelleGrille.activerModeTorique(grilleCourante.estTorique());
    grilleCourante = std::move(nouvelleGrille);
    nombreGenerations = 0;
    reactiverSiPossible();
}

const Grille& Simulation::grille() const {
    return grilleCourante;
}

int Simulation::generation() const {
    return nombreGenerations;
}

int Simulation::limite() const {
    return limiteGenerations;
}

Simulation::Etat Simulation::etat() const {
    return etatCourant;
}

bool Simulation::basculerCellule(int ligne, int colonne) {
    if (!grilleCourante.positionValide(ligne, colonne)) {
        return false;
    }
    const bool vivante = grilleCourante.getCellule(ligne, colonne).estVivante();
    if (!grilleCourante.definirVie(ligne, colonne, !vivante)) {
        return false;
    }
    reactiverSiPossible();
    return true;
}

bool Simulation::basculerObstacle(int ligne, int colonne) {
    if (!grilleCourante.positionValide(ligne, colonne)) {
        return false;
    }
    const bool obstacle = grilleCourante.getCellule(ligne, colonne).estObstacle();
    grilleCourante.definirObstacle(ligne, colonne, !obstacle);
    reactiverSiPossible();
    return true;
}

void Simulation::basculerModeTorique() {
    grilleCourante.activerModeTorique(!grilleCourante.estTorique());
    reactiverSiPossible();
}

bool Simulation::placerMotif(Motif motif, int ligne, int colonne) {
    struct DescriptionMotif {
        std::string_view cases;
        int hauteur;
        int largeur;
    };
    DescriptionMotif forme;
    switch (motif) {
        case Motif::Planeur:
            forme = {"010001111", 3, 3};
            break;
        case Motif::Clignotant:
            forme = {"111", 1, 3};
            break;
        case Motif::Bloc:
            forme = {"1111", 2, 2};
            break;
        default:
            return false;
    }

    if (ligne < 0 || ligne > grilleCourante.gethauteur() - forme.hauteur ||
        colonne < 0 || colonne > grilleCourante.getlargeur() - forme.largeur) {
        return false;
    }

    // Valide les cases ciblées avant de modifier la grille.
    for (int i = 0; i < forme.hauteur; ++i) {
        for (int j = 0; j < forme.largeur; ++j) {
            if (forme.cases[i * forme.largeur + j] == '1' &&
                grilleCourante.getCellule(ligne + i, colonne + j).estObstacle()) {
                return false;
            }
        }
    }

    for (int i = 0; i < forme.hauteur; ++i) {
        for (int j = 0; j < forme.largeur; ++j) {
            if (forme.cases[i * forme.largeur + j] == '1') {
                grilleCourante.definirVie(ligne + i, colonne + j, true);
            }
        }
    }
    reactiverSiPossible();
    return true;
}

void Simulation::reactiverSiPossible() {
    etatCourant = nombreGenerations < limiteGenerations ? Etat::EnCours : Etat::LimiteAtteinte;
}
