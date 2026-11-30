#include "Lancement_mode.h"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <thread>
#include <utility>

#include "Generation_graph.h"
#include "RegleEvolution.h"
#include "Simulation.h"
#include "lecture_fichier.h"

int LancerJeu::executer(int argc, char* argv[]) {
    try {
        const Options options = lireOptions(argc, argv);
        if (options.aide) {
            afficherAide();
            return 0;
        }
        if (options.mode == "tous" || options.mode == "graphique") {
            lancerGraphique(options.fichier, options.limite);
        }
        if (options.mode == "tous" || options.mode == "console") {
            lancerConsole(options.fichier, options.limite);
        }
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }
    return 0;
}

LancerJeu::Options LancerJeu::lireOptions(int argc, char* argv[]) {
    Options options;
    if (argc < 2) {
        return options;
    }

    const std::string_view premier(argv[1]);
    if (premier == "--help" || premier == "-h") {
        options.aide = true;
        return options;
    }
    if (premier != "graphique" && premier != "console" && premier != "tous") {
        throw std::invalid_argument("Choisis graphique, console ou tous comme mode. Utilise --help pour l'aide.");
    }
    options.mode = premier;

    bool fichierFourni = false;
    bool limiteFournie = false;
    for (int i = 2; i < argc; ++i) {
        const std::string_view argument(argv[i]);
        if (argument == "--iterations") {
            if (limiteFournie || i + 1 >= argc) {
                throw std::invalid_argument("Indique une seule limite entière après --iterations.");
            }
            const std::string_view valeur(argv[++i]);
            const auto fin = valeur.data() + valeur.size();
            const auto resultat = std::from_chars(valeur.data(), fin, options.limite);
            if (resultat.ec != std::errc{} || resultat.ptr != fin || options.limite < 0) {
                throw std::invalid_argument("La limite doit être un entier positif ou nul.");
            }
            limiteFournie = true;
        } else if (fichierFourni) {
            throw std::invalid_argument("Indique un seul fichier de grille. Utilise --help pour l'aide.");
        } else {
            options.fichier = argument;
            fichierFourni = true;
        }
    }
    return options;
}

void LancerJeu::afficherAide() {
    std::cout << "app [graphique|console|tous] [fichier] [--iterations N]\n"
              << "Par défaut, les deux modes utilisent Grille/grille.txt avec une limite de "
              << limiteParDefaut << " générations.\n"
              << "Avec GNU Make, utilise FICHIER pour la grille et ITERATIONS pour la limite.\n";
}

unsigned int LancerJeu::choisirNombreTravailleurs(const Grille& grille) {
    const auto nombreCellules = static_cast<std::size_t>(grille.getlargeur()) * grille.gethauteur();
    // Sur une petite grille, lancer les tâches coûte plus cher que le calcul.
    if (nombreCellules < 16'384) {
        return 1;
    }
    return std::clamp(std::thread::hardware_concurrency(), 1u, 8u);
}

void LancerJeu::lancerGraphique(const std::string& nomFichier, int limite) {
    Grille grille = lireGrille(nomFichier);
    RegleConway regle;
    const unsigned int travailleurs = choisirNombreTravailleurs(grille);
    Simulation simulation(std::move(grille), regle, limite, travailleurs);
    Graphique graphique;
    graphique.lancer(simulation);
}

void LancerJeu::lancerConsole(const std::string& nomFichier, int limite) {
    const auto delai = std::chrono::milliseconds(500);

    // Charge la grille de départ depuis le fichier.
    Grille grille = lireGrille(nomFichier);

    // Relie les bords opposés pour le calcul des voisines.
    grille.activerModeTorique();

    // Utilise les règles du jeu de la vie de Conway.
    RegleConway regle;
    const unsigned int travailleurs = choisirNombreTravailleurs(grille);
    Simulation simulation(std::move(grille), regle, limite, travailleurs);

    while (simulation.etat() == Simulation::Etat::EnCours) {
        // Attend une demi-seconde avant de calculer la génération suivante.
        std::this_thread::sleep_for(delai);
        simulation.avancer();

        // Remplace le contenu de grille.txt par la nouvelle grille.
        ecrireGrille(nomFichier, simulation.grille());

        // Efface le terminal et replace le curseur en haut à gauche.
        std::cout << "\x1B[2J\x1B[H";

        std::cout << "Generation " << simulation.generation() << '\n';
        afficherGrille(simulation.grille());
    }
}
