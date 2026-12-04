#pragma once

struct ParametresSimulation;

// Contrat pour tout écran d'accueil
// permettant de configurer la simulation avant son lancement.
class MenuConfiguration {
public:
    virtual ~MenuConfiguration() = default;

    // Modifie params selon les choix de l'utilisateur.
    // Renvoie true pour lancer la simulation, false pour quitter l'application.
    virtual bool configurer(ParametresSimulation& params) = 0;
};