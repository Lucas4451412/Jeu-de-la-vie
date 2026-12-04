#pragma once

#include "Affichage.h"

class Grille;

// Pilote la simulation en mode texte dans le terminal avec sauvegarde à chaque pas.
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(int delaiMs = 500);

    void lancer(Simulation& simulation) override;

private:
    static void afficherEnTete(const Simulation& simulation);
    static void afficherGrille(const Grille& grille);
    static void afficherFin(const Simulation& simulation);
    
    int delaiMs;
};