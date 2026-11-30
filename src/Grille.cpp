#include "Grille.h"
#include "RegleEvolution.h"
#include <algorithm>
#include <future>
#include <stdexcept>


Grille::Grille() : Grille(1, 1) {}

Grille::Grille(int l, int h) : largeur(l), hauteur(h) {
        if (l <= 0 || h <= 0) {
            throw std::invalid_argument("Les dimensions doivent être positives.");
        }

        // Remplit la grille avec h lignes de l cellules chacune.
        cellules.resize(h, std::vector<Cellule>(l));
}

void Grille::activerModeTorique(bool actif) {
        torique = actif;
}

bool Grille::estTorique() const {
    return torique;
}

// Vérifie que les coordonnées correspondent à une case de la grille.
bool Grille::positionValide(int ligne, int colonne) const {
    if (ligne >= 0 && ligne < hauteur
        && colonne >= 0 && colonne < largeur) {
        return true;
    }

    return false;
}

int Grille::compterVoisinsVivants(int ligne, int colonne) const {
    int voisinsVivants = 0;

    int haut = ligne - 1;
    int bas = ligne + 1;
    int gauche = colonne - 1;
    int droite = colonne + 1;

    if (torique) {
        // Ramène chaque indice qui dépasse sur le bord opposé.
        haut   = (haut + hauteur) % hauteur;
        bas    = bas % hauteur;
        gauche = (gauche + largeur) % largeur;
        droite = droite % largeur;

        // Sur une petite grille, -1 indique une direction à ignorer pour ne pas compter 2 fois la même voisine
        if (hauteur == 1) {
            haut = -1;
        }
        if (hauteur <= 2) {
            bas = -1;
        }
        if (largeur == 1) {
            gauche = -1;
        }
        if (largeur <= 2) {
            droite = -1;
        }
    }

    // Les trois voisines du haut.
    if (positionValide(haut, gauche)) {
        voisinsVivants += cellules[haut][gauche].estVivante();
    }
    if (positionValide(haut, colonne)) {
        voisinsVivants += cellules[haut][colonne].estVivante();
    }
    if (positionValide(haut, droite)) {
        voisinsVivants += cellules[haut][droite].estVivante();
    }

    // Les deux voisines sur la même ligne.
    if (positionValide(ligne, gauche)) {
        voisinsVivants += cellules[ligne][gauche].estVivante();
    }
    if (positionValide(ligne, droite)) {
        voisinsVivants += cellules[ligne][droite].estVivante();
    }

    // Les trois voisines du bas.
    if (positionValide(bas, gauche)) {
        voisinsVivants += cellules[bas][gauche].estVivante();
    }
    if (positionValide(bas, colonne)) {
        voisinsVivants += cellules[bas][colonne].estVivante();
    }
    if (positionValide(bas, droite)) {
        voisinsVivants += cellules[bas][droite].estVivante();
    }

    return voisinsVivants;
}

int Grille::getlargeur() const {
    return this->largeur;
}

int Grille::gethauteur() const {
    return this->hauteur;
}

// Donne accès à une cellule en lecture seule.
const Cellule& Grille::getCellule(int ligne, int colonne) const {
    if (!positionValide(ligne, colonne)) {
        throw std::out_of_range("Position en dehors de la grille");
    }

    return cellules[ligne][colonne];
}

// Change l'état de la cellule et indique si l'opération a réussi.
bool Grille::definirEtatCellule(int ligne, int colonne, EtatCellule* nouvelEtat) {
    if (!positionValide(ligne, colonne) || nouvelEtat == nullptr ||
        cellules[ligne][colonne].estObstacle()) {
        return false;
    }

    cellules[ligne][colonne].definirEtat(nouvelEtat);
    return true;
}

bool Grille::definirVie(int ligne, int colonne, bool vivante) {
    if (!positionValide(ligne, colonne) || cellules[ligne][colonne].estObstacle()) {
        return false;
    }

    cellules[ligne][colonne].definirVie(vivante);
    return true;
}

bool Grille::definirObstacle(int ligne, int colonne, bool obstacle) {
    if (!positionValide(ligne, colonne)) {
        return false;
    }

    cellules[ligne][colonne].definirObstacle(obstacle);
    return true;
}

bool Grille::evoluer(const RegleEvolution& regle, unsigned int nombreTravailleurs) {
    std::vector<std::vector<bool>> etatsSuivants(
        hauteur, std::vector<bool>(largeur)
    );

    // Chaque tâche calcule des lignes entières à partir de la génération actuelle.
    const auto calculerLignes = [this, &regle, &etatsSuivants](int debut, int fin) {
        bool changement = false;
        for (int ligne = debut; ligne < fin; ++ligne) {
            for (int colonne = 0; colonne < largeur; ++colonne) {
                const Cellule& cellule = cellules[ligne][colonne];
                const bool vivante = cellule.estVivante();
                const bool vivanteEnsuite = cellule.estObstacle()
                    ? vivante
                    : regle.determinerEtatSuivant(vivante, compterVoisinsVivants(ligne, colonne));

                etatsSuivants[ligne][colonne] = vivanteEnsuite;
                changement = changement || (vivanteEnsuite != vivante);
            }
        }
        return changement;
    };

    const int nombreTaches = static_cast<int>(
        std::min(nombreTravailleurs, static_cast<unsigned int>(hauteur))
    );
    bool aChange = false;
    if (nombreTaches <= 1) {
        aChange = calculerLignes(0, hauteur);
    } else {
        std::vector<std::future<bool>> calculs;
        calculs.reserve(nombreTaches);
        const int lignesParTache = hauteur / nombreTaches;
        const int lignesRestantes = hauteur % nombreTaches;
        int debut = 0;
        for (int tache = 0; tache < nombreTaches; ++tache) {
            const int fin = debut + lignesParTache + (tache < lignesRestantes);
            calculs.push_back(std::async(std::launch::async, calculerLignes, debut, fin));
            debut = fin;
        }

        // Attend les résultats et propage les exceptions avant de modifier la grille.
        for (auto& calcul : calculs) {
            const bool changement = calcul.get();
            aChange = aChange || changement;
        }
    }

    for (int ligne = 0; ligne < hauteur; ++ligne) {
        for (int colonne = 0; colonne < largeur; ++colonne) {
            cellules[ligne][colonne].definirVie(etatsSuivants[ligne][colonne]);
        }
    }

    return aChange;
}
