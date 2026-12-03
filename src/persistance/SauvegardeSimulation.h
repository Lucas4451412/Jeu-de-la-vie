#pragma once

#include <filesystem>
#include <string>

class Simulation;

// Enregistre l'état de la grille à chaque génération dans un dossier dédié sous out/.
class SauvegardeSimulation {
public:
    explicit SauvegardeSimulation(const std::string& suffixeMode = "",
                                  const std::filesystem::path& dossierRacine = "out");

    // Enregistre la grille courante sous gen_XXXX.txt
    void enregistrer(const Simulation& simulation);

    const std::filesystem::path& dossierSortie() const;

private:
    static std::string horodatageActuel();

    std::filesystem::path dossierExecution;
    int derniereGenerationSauvegardee = -1;
};