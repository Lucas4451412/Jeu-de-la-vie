#pragma once

#include <memory>
#include <string>

class Affichage;
class MenuConfiguration;

// Contrat permettant au use_case de demander un affichage sans connaître SFML ni la console.
class FabriqueAffichage {
public:
    virtual ~FabriqueAffichage() = default;
    virtual std::unique_ptr<Affichage> creer(const std::string& mode) const = 0;
    virtual std::unique_ptr<MenuConfiguration> creerMenu() const = 0;
};