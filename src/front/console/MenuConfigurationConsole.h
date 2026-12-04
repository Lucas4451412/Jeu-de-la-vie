#pragma once

#include <string>
#include "MenuConfiguration.h"

// Interface console permettant de paramétrer le jeu et gérer les presets.
class MenuConfigurationConsole : public MenuConfiguration {
public:
    bool configurer(ParametresSimulation& params) override;

private:
    static void afficherTableauDeBord(const ParametresSimulation& params, const std::string& message);
    static void choisirSourceGrille(ParametresSimulation& params, std::string& message);
    static void choisirRegle(ParametresSimulation& params);
    static void choisirModeAffichage(ParametresSimulation& params);
    static void chargerPreset(ParametresSimulation& params, std::string& message);
    static void sauvegarderPreset(const ParametresSimulation& params, std::string& message);

    static int lireEntier(const std::string& invite, int min, int max);
    static double lireReel(const std::string& invite, double min, double max);
    static std::string lireLigne();
};