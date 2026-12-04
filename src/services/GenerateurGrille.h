#pragma once

#include <optional>
#include "Grille.h"

// Service pur responsable de la création procédurale de grilles en mémoire.
class GenerateurGrille {
public:
    // Crée une grille composée uniquement de cellules mortes.
    static Grille creerVide(int largeur, int hauteur);

    // Crée une grille peuplée aléatoirement selon une densité de cellules vivantes (entre 0.0 et 1.0)
    // et une densité optionnelle d'obstacles (entre 0.0 et 1.0).
    static Grille creerAleatoire(int largeur, int hauteur,
                                 double densiteVivantes = 0.30,
                                 double densiteObstacles = 0.0,
                                 std::optional<unsigned int> graine = std::nullopt);
};