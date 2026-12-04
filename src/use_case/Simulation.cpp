#include "Simulation.h"
#include "ObservateurSimulation.h"

#include <array>
#include <stdexcept>
#include <string_view>
#include <utility>

// Copie la grille de départ avant de transférer son contenu à la grille courante.
Simulation::Simulation(Grille grille, const RegleEvolution& regle, int limite)
    : grilleInitiale(grille), grilleCourante(std::move(grille)), regle(regle),
      limiteGenerations(limite) {
    if (limite < 0) {
        throw std::invalid_argument("Le nombre maximal de générations doit être positif ou nul.");
    }
    // Une limite de zéro arrête la simulation dès la grille de départ.
    reactiverSiPossible();
}

void Simulation::ajouterObservateur(ObservateurSimulation& observateur) {
    observateurs.push_back(&observateur);
    // Notifie immédiatement l'état courant (ex: génération 0 à l'enregistrement).
    observateur.surMiseAJour(*this);
}

void Simulation::notifierObservateurs() const {
    for (ObservateurSimulation* observateur : observateurs) {
        observateur->surMiseAJour(*this);
    }
}

void Simulation::avancer() {
    if (etatCourant != Etat::EnCours) {
        return;
    }

    const bool aChange = grilleCourante.evoluer(regle);
    // Un pas achevé compte aussi quand il aboutit à une grille stable.
    nombreGenerations++;
    // En fin de pas, la stabilité a priorité sur l'arrêt à la limite.
    if (!aChange) {
        etatCourant = Etat::Stable;
        notifierObservateurs();
        return;
    }
    reactiverSiPossible();
    notifierObservateurs();
}

void Simulation::redemarrer() {
    // Recharge les cellules de départ en gardant la topologie choisie en cours de jeu.
    Grille nouvelleGrille = grilleInitiale;
    nouvelleGrille.activerModeTorique(grilleCourante.estTorique());
    grilleCourante = std::move(nouvelleGrille);
    nombreGenerations = 0;
    reactiverSiPossible();
    notifierObservateurs();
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
    // Vérifie la position avant getCellule, qui lève une exception en dehors de la grille.
    if (!grilleCourante.positionValide(ligne, colonne)) {
        return false;
    }
    const bool vivante = grilleCourante.getCellule(ligne, colonne).estVivante();
    // La grille refuse une modification de vie sur un obstacle.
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
    // La commande bascule le gel de la case en conservant sa valeur vivante ou morte.
    grilleCourante.definirObstacle(ligne, colonne, !obstacle);
    reactiverSiPossible();
    return true;
}

void Simulation::basculerModeTorique() {
    grilleCourante.activerModeTorique(!grilleCourante.estTorique());
    // Le nouveau voisinage peut réactiver une grille stable.
    reactiverSiPossible();
}

const RegleEvolution& Simulation::regleActive() const {
    return regle;
}

bool Simulation::placerMotif(const Motif& motif, int ligne, int colonne) {
    // Toutes les lignes utilisées d'un motif ont la même largeur.
    const int hauteurMotif = motif.getHauteur();
    const int largeurMotif = motif.getLargeur();

    // Soustrait la taille de la forme pour que le rectangle entier reste dans la grille.
    if (ligne < 0 || ligne > grilleCourante.getHauteur() - hauteurMotif ||
        colonne < 0 || colonne > grilleCourante.getLargeur() - largeurMotif) {
        return false;
    }

    // 1. Vérifie qu'aucune case ciblée n'est un obstacle.
    for (int l = 0; l < hauteurMotif; l++) {
        for (int c = 0; c < largeurMotif; c++) {
            if (motif.estVivante(l, c) && grilleCourante.getCellule(ligne + l, colonne + c).estObstacle()) {
                return false;
            }
        }
    }

    // 2. Applique le motif
    for (int l = 0; l < hauteurMotif; l++) {
        for (int c = 0; c < largeurMotif; c++) {
            if (motif.estVivante(l, c)) {
                grilleCourante.definirVie(ligne + l, colonne + c, true);
            }
        }
    }

    reactiverSiPossible();
    return true;
}

void Simulation::reactiverSiPossible() {
    // Une édition peut relancer une grille stable tant que le compteur permet un autre pas.
    if (nombreGenerations < limiteGenerations) {
        etatCourant = Etat::EnCours;
    } else {
        etatCourant = Etat::LimiteAtteinte;
    }
}
