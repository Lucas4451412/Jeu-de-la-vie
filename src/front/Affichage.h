#pragma once

class Simulation;

// Contrat commun à tous les modes de rendu et d'interaction du jeu.
class Affichage {
public:
    virtual ~Affichage() = default;

    // Lance la boucle d'exécution et d'affichage pour la simulation fournie.
    virtual void lancer(Simulation& simulation) = 0;
};