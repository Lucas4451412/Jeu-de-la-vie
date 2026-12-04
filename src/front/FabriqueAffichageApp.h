#pragma once

#include <memory>
#include <stdexcept>
#include <string>

#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "FabriqueAffichage.h"
#include "MenuConfigurationConsole.h"

// Implémentation concrète liant les noms de modes aux classes du front.
class FabriqueAffichageApp : public FabriqueAffichage {
public:
    std::unique_ptr<Affichage> creer(const std::string& mode) const override {
        if (mode == "graphique") {
            return std::make_unique<AffichageGraphique>();
        }
        if (mode == "console") {
            return std::make_unique<AffichageConsole>();
        }
        throw std::invalid_argument("Mode d'affichage inconnu : " + mode);
    }

    std::unique_ptr<MenuConfiguration> creerMenu() const override {
        return std::make_unique<MenuConfigurationConsole>();
    }
};