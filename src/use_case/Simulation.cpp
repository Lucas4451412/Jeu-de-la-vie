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

bool Simulation::placerMotif(Motif motif, int ligne, int colonne) {
    // Chaque chaîne dessine une ligne du motif. Les formes proposées ont au plus trois lignes.
    // string_view donne accès aux chaînes constantes sans en copier les caractères.
    std::array<std::string_view, 3> lignesMotif{};
    int hauteurMotif = 0;
    switch (motif) {
        case Motif::Planeur:
            lignesMotif = {
                "010",
                "001",
                "111"
            };
            hauteurMotif = 3;
            break;
        case Motif::Clignotant:
            lignesMotif = {"111"};
            hauteurMotif = 1;
            break;
        case Motif::Bloc:
            lignesMotif = {
                "11",
                "11"
            };
            hauteurMotif = 2;
            break;
        default:
            return false;
    }

    // Toutes les lignes utilisées d'un motif ont la même largeur.
    const int largeurMotif = static_cast<int>(lignesMotif[0].size());
    // Soustrait la taille de la forme pour que le rectangle entier reste dans la grille.
    if (ligne < 0 || ligne > grilleCourante.getHauteur() - hauteurMotif ||
        colonne < 0 || colonne > grilleCourante.getLargeur() - largeurMotif) {
        return false;
    }

    // Valide les cases ciblées avant de modifier la grille.
    // Un 1 indique une case à rendre vivante. Un 0 garde l'état de la case.
    for (int ligneMotif = 0; ligneMotif < hauteurMotif; ++ligneMotif) {
        for (int colonneMotif = 0; colonneMotif < largeurMotif; ++colonneMotif) {
            if (lignesMotif[ligneMotif][colonneMotif] != '1') {
                continue;
            }

            // Ajoute le décalage dans le motif aux coordonnées de son coin supérieur gauche.
            const Cellule& cellule = grilleCourante.getCellule(
                ligne + ligneMotif, colonne + colonneMotif
            );
            if (cellule.estObstacle()) {
                return false;
            }
        }
    }

    // La seconde passe pose le motif après la validation de toutes les cases à rendre vivantes.
    for (int ligneMotif = 0; ligneMotif < hauteurMotif; ++ligneMotif) {
        for (int colonneMotif = 0; colonneMotif < largeurMotif; ++colonneMotif) {
            if (lignesMotif[ligneMotif][colonneMotif] == '1') {
                grilleCourante.definirVie(ligne + ligneMotif, colonne + colonneMotif, true);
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
