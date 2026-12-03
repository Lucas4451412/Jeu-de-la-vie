#pragma once

#include "Affichage.h"

class Grille;

// Pilote la simulation en mode texte dans le terminal avec sauvegarde à chaque pas.
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(int delaiMs = 500, bool sauvegarder = true);

    void lancer(Simulation& simulation) override;

private:
    static void afficherGrille(const Grille& grille);
    
    int delaiMs;
    bool sauvegarder;
};