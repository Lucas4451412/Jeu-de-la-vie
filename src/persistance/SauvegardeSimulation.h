#pragma once

#include <filesystem>
#include <string>

#include "ObservateurSimulation.h"

class Simulation;

// Enregistre l'état de la grille à chaque génération dans un dossier dédié sous out/.
class SauvegardeSimulation : public ObservateurSimulation {
public:
    explicit SauvegardeSimulation(const std::string& suffixeMode = "",
                                  const std::filesystem::path& dossierRacine = "out");

    void surMiseAJour(const Simulation& simulation) override;
    const std::filesystem::path& dossierSortie() const;

private:
    static std::string horodatageActuel();

    std::filesystem::path dossierExecution;
    int derniereGenerationSauvegardee = -1;
};