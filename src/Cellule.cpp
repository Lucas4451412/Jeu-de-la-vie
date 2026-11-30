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
    static EtatVivante etatVivant;
    static EtatMorte etatMort;
    definirEtat(vivante ? static_cast<EtatCellule*>(&etatVivant) : &etatMort);
}

bool Cellule::estObstacle() const {
    return obstacle;
}

void Cellule::definirObstacle(bool obstacle) {
    if (obstacle && !this->obstacle) {
        // Conserve la valeur même si l'objet d'état fourni par l'appelant évolue.
        definirVie(estVivante());
    }
    this->obstacle = obstacle;
}

bool EtatVivante::estVivante() const {
        return true;
}

bool EtatMorte::estVivante() const {
        return false;
}
