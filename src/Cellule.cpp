#include "Cellule.h"

Cellule::Cellule() {
    definirVie(false);
}


bool Cellule::estVivante() const {
    return etat->estVivante();
}

void Cellule::definirEtat(EtatCellule* nouvelEtat) {
    if (!obstacle) {
        etat = nouvelEtat;
    }
}

void Cellule::definirVie(bool vivante) {
    // Ces deux objets static durent tout le programme et sont partagés entre les cellules.
    static EtatVivante etatVivant;
    static EtatMorte etatMort;

    // Les deux classes héritent d'EtatCellule. Le même type de pointeur accepte leurs adresses.
    if (vivante) {
        definirEtat(&etatVivant);
    } else {
        definirEtat(&etatMort);
    }
}

bool Cellule::estObstacle() const {
    return obstacle;
}

void Cellule::definirObstacle(bool obstacle) {
    if (obstacle && !this->obstacle) {
        // Conserve la valeur même si l'objet d'état fourni par l'appelant évolue.
        const bool vieAvantGel = estVivante();
        definirVie(vieAvantGel);
    }
    // Pose le drapeau après la mémorisation car definirEtat protège les obstacles.
    this->obstacle = obstacle;
}

bool EtatVivante::estVivante() const {
        return true;
}

bool EtatMorte::estVivante() const {
        return false;
}
