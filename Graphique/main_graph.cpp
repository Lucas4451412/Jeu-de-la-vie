#include "Lecture_fichier.h"
#include "Generation_graph.h"
#include "Grille.h"


int main() {
    Grille grille = lireGrille("grille.txt");

    Graphique graphique;
    graphique.lancer(grille);

    return 0;
}