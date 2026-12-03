#pragma once

#include <string>

#include "Affichage.h"

// Pilote la simulation en mode texte dans le terminal avec sauvegarde à chaque pas.
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(std::string fichierSauvegarde = "", int delaiMs = 500);

    void lancer(Simulation& simulation) override;

private:
    std::string fichierSauvegarde;
    int delaiMs;
};