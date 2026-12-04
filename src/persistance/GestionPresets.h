#pragma once

#include <filesystem>
#include <string>
#include <vector>

struct ParametresSimulation;

// Gère l'enregistrement et le chargement des configurations de lancement dans presets/.
class GestionPresets {
public:
    explicit GestionPresets(std::filesystem::path dossierPresets = "presets");

    void sauvegarder(const std::string& nomPreset, const ParametresSimulation& params) const;
    ParametresSimulation charger(const std::string& nomPreset) const;

    // Renvoie la liste des noms de presets disponibles (sans extension).
    std::vector<std::string> listerPresets() const;

    // Renvoie la liste des fichiers de grilles disponibles dans grilles/.
    static std::vector<std::string> listerGrilles(const std::filesystem::path& dossierGrilles = "grilles");

private:
    std::filesystem::path cheminPreset(const std::string& nomPreset) const;
    std::filesystem::path dossier;
};