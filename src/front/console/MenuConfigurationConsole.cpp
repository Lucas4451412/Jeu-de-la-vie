#include "MenuConfigurationConsole.h"

#include <exception>
#include <iostream>
#include <limits>
#include <vector>

#include "GestionPresets.h"
#include "LancementMode.h"

bool MenuConfigurationConsole::configurer(ParametresSimulation& params) {
    // Par défaut dans le menu interactif, le mode graphique seul est plus agréable que "tous".
    if (params.mode == "tous") {
        params.mode = "graphique";
    }

    std::string message;
    while (true) {
        afficherTableauDeBord(params, message);
        message.clear();

        std::cout << "\nTon choix : ";
        const std::string choix = lireLigne();

        if (choix == "1") {
            choisirSourceGrille(params, message);
        } else if (choix == "2") {
            params.limiteIterations = lireEntier("Nombre max d'iterations (0 = aucune) : ", 0, 1000000);
        } else if (choix == "3") {
            params.torique = !params.torique;
        } else if (choix == "4") {
            choisirRegle(params);
        } else if (choix == "5") {
            choisirModeAffichage(params);
        } else if (choix == "6") {
            params.sauvegarderIterations = !params.sauvegarderIterations;
        } else if (choix == "7") {
            chargerPreset(params, message);
        } else if (choix == "8") {
            sauvegarderPreset(params, message);
        } else if (choix == "0" || choix.empty()) {
            return true; // Lancer la simulation
        } else if (choix == "q" || choix == "Q") {
            return false; // Quitter
        } else {
            message = "Option invalide.";
        }
    }
}

void MenuConfigurationConsole::afficherTableauDeBord(const ParametresSimulation& params,
                                                     const std::string& message) {
    std::cout << "\x1B[2J\x1B[H";
    std::cout << "====================================================\n"
              << "             JEU DE LA VIE - CONFIGURATION          \n"
              << "====================================================\n\n";

    std::cout << "  [1] Source de grille : ";
    if (params.sourceGrille == SourceGrille::Fichier) {
        std::cout << "Fichier (" << params.fichierGrille << ")\n";
    } else if (params.sourceGrille == SourceGrille::Aleatoire) {
        std::cout << "Aleatoire (" << params.largeur << "x" << params.hauteur
                  << ", vivantes=" << (params.densiteVivantes * 100) << "%"
                  << ", obstacles=" << (params.densiteObstacles * 100) << "%)\n";
    } else {
        std::cout << "Vierge / Perso (" << params.largeur << "x" << params.hauteur << ")\n";
    }

    std::cout << "  [2] Iterations max   : " << params.limiteIterations << '\n'
              << "  [3] Grille torique   : " << (params.torique ? "Oui" : "Non") << '\n'
              << "  [4] Regle d'evolution: " << params.nomRegle << '\n'
              << "  [5] Mode d'affichage : " << params.mode << '\n'
              << "  [6] Sauvegarde out/  : " << (params.sauvegarderIterations ? "Activee" : "Desactivee") << '\n'
              << "----------------------------------------------------\n"
              << "  [7] Charger un prereglage (preset)\n"
              << "  [8] Enregistrer la configuration actuelle\n"
              << "----------------------------------------------------\n"
              << "  [0] ou [Entree] LANCER LA SIMULATION\n"
              << "  [Q] Quitter\n";

    if (!message.empty()) {
        std::cout << "\n> " << message << '\n';
    }
}

void MenuConfigurationConsole::choisirSourceGrille(ParametresSimulation& params, std::string& message) {
    std::cout << "\n--- Type de grille ---\n"
              << "  1. Grille predefinie (fichier)\n"
              << "  2. Grille aleatoire\n"
              << "  3. Grille vierge (edition a la souris)\n"
              << "Choix : ";
    const std::string choix = lireLigne();

    if (choix == "1") {
        const auto fichiers = GestionPresets::listerGrilles();
        if (fichiers.empty()) {
            std::cout << "Chemin du fichier : ";
            params.fichierGrille = lireLigne();
        } else {
            std::cout << "\nGrilles disponibles dans grilles/ :\n";
            for (std::size_t i = 0; i < fichiers.size(); ++i) {
                std::cout << "  " << (i + 1) << ". " << fichiers[i] << '\n';
            }
            const int idx = lireEntier("Numero de la grille : ", 1, static_cast<int>(fichiers.size()));
            params.fichierGrille = fichiers[idx - 1];
        }
        params.sourceGrille = SourceGrille::Fichier;
    } else if (choix == "2") {
        params.sourceGrille = SourceGrille::Aleatoire;
        params.largeur = lireEntier("Largeur (5 a 200) : ", 5, 200);
        params.hauteur = lireEntier("Hauteur (5 a 200) : ", 5, 200);
        params.densiteVivantes = lireReel("Densite cellules vivantes (0.0 a 1.0) : ", 0.0, 1.0);
        params.densiteObstacles = lireReel("Densite obstacles (0.0 a 1.0) : ", 0.0, 1.0);
    } else if (choix == "3") {
        params.sourceGrille = SourceGrille::Vide;
        params.largeur = lireEntier("Largeur (5 a 200) : ", 5, 200);
        params.hauteur = lireEntier("Hauteur (5 a 200) : ", 5, 200);
    } else {
        message = "Choix annule.";
    }
}

void MenuConfigurationConsole::choisirRegle(ParametresSimulation& params) {
    std::cout << "\n--- Regle d'evolution ---\n"
              << "  1. Conway (B3/S23)\n"
              << "  2. HighLife (B36/S23)\n"
              << "  3. Day & Night (B3678/S34678)\n"
              << "Choix : ";
    const std::string choix = lireLigne();
    if (choix == "1") params.nomRegle = "conway";
    else if (choix == "2") params.nomRegle = "highlife";
    else if (choix == "3") params.nomRegle = "daynight";
}

void MenuConfigurationConsole::choisirModeAffichage(ParametresSimulation& params) {
    std::cout << "\n--- Mode d'affichage ---\n"
              << "  1. Graphique (SFML)\n"
              << "  2. Console (Terminal)\n"
              << "  3. Tous (Graphique puis Console)\n"
              << "Choix : ";
    const std::string choix = lireLigne();
    if (choix == "1") params.mode = "graphique";
    else if (choix == "2") params.mode = "console";
    else if (choix == "3") params.mode = "tous";
}

void MenuConfigurationConsole::chargerPreset(ParametresSimulation& params, std::string& message) {
    GestionPresets gestion;
    const auto presets = gestion.listerPresets();
    if (presets.empty()) {
        message = "Aucun preset enregistre dans presets/.";
        return;
    }
    std::cout << "\nPresets disponibles :\n";
    for (std::size_t i = 0; i < presets.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << presets[i] << '\n';
    }
    const int idx = lireEntier("Numero du preset (0 pour annuler) : ", 0, static_cast<int>(presets.size()));
    if (idx == 0) return;

    try {
        params = gestion.charger(presets[idx - 1]);
        message = "Preset '" + presets[idx - 1] + "' charge.";
    } catch (const std::exception& e) {
        message = e.what();
    }
}

void MenuConfigurationConsole::sauvegarderPreset(const ParametresSimulation& params, std::string& message) {
    std::cout << "Nom du preset a enregistrer (ex: mon_test) : ";
    const std::string nom = lireLigne();
    if (nom.empty()) {
        message = "Sauvegarde annulee.";
        return;
    }
    try {
        GestionPresets gestion;
        gestion.sauvegarder(nom, params);
        message = "Preset '" + nom + "' enregistre dans presets/.";
    } catch (const std::exception& e) {
        message = e.what();
    }
}

int MenuConfigurationConsole::lireEntier(const std::string& invite, int min, int max) {
    while (true) {
        std::cout << invite;
        try {
            const std::string texte = lireLigne();
            std::size_t pos = 0;
            const int val = std::stoi(texte, &pos);
            if (pos == texte.size() && val >= min && val <= max) {
                return val;
            }
        } catch (...) {}
        std::cout << "Entre un nombre entier entre " << min << " et " << max << ".\n";
    }
}

double MenuConfigurationConsole::lireReel(const std::string& invite, double min, double max) {
    while (true) {
        std::cout << invite;
        try {
            const std::string texte = lireLigne();
            std::size_t pos = 0;
            const double val = std::stod(texte, &pos);
            if (pos == texte.size() && val >= min && val <= max) {
                return val;
            }
        } catch (...) {}
        std::cout << "Entre un nombre decimal entre " << min << " et " << max << ".\n";
    }
}

std::string MenuConfigurationConsole::lireLigne() {
    std::string ligne;
    std::getline(std::cin, ligne);
    // Nettoie un éventuel '\r' sous Windows/WSL.
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
    return ligne;
}