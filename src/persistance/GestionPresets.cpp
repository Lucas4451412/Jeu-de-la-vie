#include "GestionPresets.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "LancementMode.h"

GestionPresets::GestionPresets(std::filesystem::path dossierPresets)
    : dossier(std::move(dossierPresets)) {}

std::filesystem::path GestionPresets::cheminPreset(const std::string& nomPreset) const {
    if (nomPreset.empty() || nomPreset.find('/') != std::string::npos ||
        nomPreset.find('\\') != std::string::npos) {
        throw std::invalid_argument("Nom de preset invalide.");
    }
    return dossier / (nomPreset + ".cfg");
}

void GestionPresets::sauvegarder(const std::string& nomPreset, const ParametresSimulation& params) const {
    std::error_code erreur;
    std::filesystem::create_directories(dossier, erreur);

    const std::filesystem::path chemin = cheminPreset(nomPreset);
    std::ofstream fichier(chemin, std::ios::trunc);
    if (!fichier) {
        throw std::runtime_error("Impossible d'enregistrer le preset : " + chemin.string());
    }

    std::string sourceStr = "fichier";
    if (params.sourceGrille == SourceGrille::Aleatoire) sourceStr = "aleatoire";
    else if (params.sourceGrille == SourceGrille::Vide) sourceStr = "vide";

    fichier << "mode=" << params.mode << '\n'
            << "source=" << sourceStr << '\n'
            << "fichier=" << params.fichierGrille << '\n'
            << "largeur=" << params.largeur << '\n'
            << "hauteur=" << params.hauteur << '\n'
            << "densiteVivantes=" << params.densiteVivantes << '\n'
            << "densiteObstacles=" << params.densiteObstacles << '\n'
            << "regle=" << params.nomRegle << '\n'
            << "iterations=" << params.limiteIterations << '\n'
            << "torique=" << (params.torique ? 1 : 0) << '\n'
            << "sauvegarder=" << (params.sauvegarderIterations ? 1 : 0) << '\n';
}

ParametresSimulation GestionPresets::charger(const std::string& nomPreset) const {
    const std::filesystem::path chemin = cheminPreset(nomPreset);
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Preset introuvable : " + chemin.string());
    }

    ParametresSimulation params;
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        const std::size_t egal = ligne.find('=');
        if (egal == std::string::npos) continue;

        const std::string cle = ligne.substr(0, egal);
        const std::string val = ligne.substr(egal + 1);

        if (cle == "mode") params.mode = val;
        else if (cle == "source") {
            if (val == "aleatoire") params.sourceGrille = SourceGrille::Aleatoire;
            else if (val == "vide") params.sourceGrille = SourceGrille::Vide;
            else params.sourceGrille = SourceGrille::Fichier;
        }
        else if (cle == "fichier") params.fichierGrille = val;
        else if (cle == "largeur") params.largeur = std::stoi(val);
        else if (cle == "hauteur") params.hauteur = std::stoi(val);
        else if (cle == "densiteVivantes") params.densiteVivantes = std::stod(val);
        else if (cle == "densiteObstacles") params.densiteObstacles = std::stod(val);
        else if (cle == "regle") params.nomRegle = val;
        else if (cle == "iterations") params.limiteIterations = std::stoi(val);
        else if (cle == "torique") params.torique = (val == "1");
        else if (cle == "sauvegarder") params.sauvegarderIterations = (val == "1");
    }
    return params;
}

std::vector<std::string> GestionPresets::listerPresets() const {
    std::vector<std::string> resultat;
    if (!std::filesystem::exists(dossier)) {
        return resultat;
    }
    for (const auto& entree : std::filesystem::directory_iterator(dossier)) {
        if (entree.is_regular_file() && entree.path().extension() == ".cfg") {
            resultat.push_back(entree.path().stem().string());
        }
    }
    std::sort(resultat.begin(), resultat.end());
    return resultat;
}

std::vector<std::string> GestionPresets::listerGrilles(const std::filesystem::path& dossierGrilles) {
    std::vector<std::string> resultat;
    if (!std::filesystem::exists(dossierGrilles)) {
        return resultat;
    }
    for (const auto& entree : std::filesystem::directory_iterator(dossierGrilles)) {
        if (entree.is_regular_file() && entree.path().extension() == ".txt") {
            resultat.push_back(entree.path().generic_string());
        }
    }
    std::sort(resultat.begin(), resultat.end());
    return resultat;
}