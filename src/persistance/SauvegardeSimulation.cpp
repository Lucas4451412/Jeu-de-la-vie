#include "SauvegardeSimulation.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "LectureFichier.h"
#include "Simulation.h"

SauvegardeSimulation::SauvegardeSimulation(const std::string& suffixeMode,
                                           const std::filesystem::path& dossierRacine) {
    std::string nomDossier = horodatageActuel();
    if (!suffixeMode.empty()) {
        nomDossier += "_" + suffixeMode;
    }

    dossierExecution = dossierRacine / nomDossier;
    std::error_code erreur;
    std::filesystem::create_directories(dossierExecution, erreur);
    if (erreur) {
        throw std::runtime_error("Impossible de créer le dossier de sortie : " + dossierExecution.string());
    }
}

void SauvegardeSimulation::surMiseAJour(const Simulation& simulation) {
    const int gen = simulation.generation();
    if (gen == derniereGenerationSauvegardee) {
        return;
    }

    std::ostringstream nomFichier;
    nomFichier << "gen_" << std::setw(4) << std::setfill('0') << gen << ".txt";

    const std::filesystem::path cheminComplet = dossierExecution / nomFichier.str();
    ecrireGrille(cheminComplet.string(), simulation.grille());
    derniereGenerationSauvegardee = gen;
}

const std::filesystem::path& SauvegardeSimulation::dossierSortie() const {
    return dossierExecution;
}

std::string SauvegardeSimulation::horodatageActuel() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm calendar{};
    #if defined(_WIN32)
        localtime_s(&calendar, &time);
    #else
        localtime_r(&time, &calendar);
    #endif

    std::ostringstream flux;
    flux << std::put_time(&calendar, "%Y-%m-%d_%H-%M-%S");
    return flux.str();
}