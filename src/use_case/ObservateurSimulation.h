#pragma once

class Simulation;

// Contrat pour réagir aux évolutions de la simulation (sauvegarde, statistiques, logs)
// sans polluer le métier ni l'affichage.
class ObservateurSimulation {
public:
    virtual ~ObservateurSimulation() = default;

    // Appelé à l'initialisation (génération 0) puis après chaque évolution de la grille.
    virtual void surMiseAJour(const Simulation& simulation) = 0;
};