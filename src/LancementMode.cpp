#include "LancementMode.h"

#include <charconv>
#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>

#include "GenerationGraph.h"
#include "RegleEvolution.h"
#include "Simulation.h"
#include "LectureFichier.h"

int LancerJeu::executer(int argc, char* argv[]) {
    try {
        const Options options = lireOptions(argc, argv);
        if (options.aide) {
            afficherAide();
            return 0;
        }
        // En mode « tous », la console démarre après la fermeture de la fenêtre.
        if (options.mode == "tous" || options.mode == "graphique") {
            lancerGraphique(options.fichier, options.limite);
        }
        if (options.mode == "tous" || options.mode == "console") {
            lancerConsole(options.fichier, options.limite);
        }
    } catch (const std::exception& erreur) {
        // Les erreurs d'arguments, de lecture ou de simulation remontent jusqu'ici.
        std::cerr << erreur.what() << '\n';
        return 1;
    }
    return 0;
}

LancerJeu::Options LancerJeu::lireOptions(int argc, char* argv[]) {
    Options options;
    // argv[0] est le nom du programme. Le mode, s'il est donné, est dans argv[1].
    if (argc < 2) {
        return options;
    }

    const std::string mode = argv[1];
    if (mode == "--help" || mode == "-h") {
        options.aide = true;
        return options;
    }
    const bool modeReconnu = mode == "graphique" || mode == "console" || mode == "tous";
    if (!modeReconnu) {
        throw std::invalid_argument("Choisis graphique, console ou tous comme mode");
    }
    options.mode = mode;

    // Les arguments suivants peuvent préciser un fichier et une limite, dans les deux ordres.
    bool fichierFourni = false;
    bool limiteFournie = false;
    for (int i = 2; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--iterations") {
            if (limiteFournie || i + 1 >= argc) {
                throw std::invalid_argument("Indique une seule limite entière après --iterations.");
            }
            // L'argument suivant est la valeur de l'option. On le consomme dans ce tour.
            ++i;
            options.limite = lireLimiteIterations(argv[i]);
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

int LancerJeu::lireLimiteIterations(const std::string& texte) {
    int limite = 0;
    // from_chars lit les caractères entre le début du texte et la borne de fin exclue.
    const char* debut = texte.data();
    const char* fin = debut + texte.size();
    const auto conversion = std::from_chars(debut, fin, limite);
    // La lecture doit réussir et atteindre la fin. Ainsi, «12abc» est refusé.
    const bool nombreComplet = conversion.ec == std::errc{} && conversion.ptr == fin;
    if (!nombreComplet || limite < 0) {
        throw std::invalid_argument("La limite doit être un entier positif ou nul.");
    }
    return limite;
}

void LancerJeu::afficherAide() {
    std::cout << "app [graphique|console|tous] [fichier] [--iterations N]\n"
              << "Par défaut, les deux modes utilisent Grille/grille.txt avec une limite de "
              << limiteParDefaut << " générations.\n"
              << "Utilise FICHIER pour la grille et ITERATIONS pour la limite.\n";
}

void LancerJeu::lancerGraphique(const std::string& nomFichier, int limite) {
    Grille grille = lireGrille(nomFichier);
    RegleConway regle;
    // La simulation garde une référence vers regle, créée avant elle dans cette fonction.
    // std::move transmet le tableau de grille à la simulation en évitant une copie supplémentaire.
    Simulation simulation(std::move(grille), regle, limite);
    Graphique graphique;
    graphique.lancer(simulation);
}

void LancerJeu::lancerConsole(const std::string& nomFichier, int limite) {
    const std::chrono::milliseconds delai(500);

    // Charge la grille de départ depuis le fichier.
    Grille grille = lireGrille(nomFichier);

    // Relie les bords opposés pour le calcul des voisines.
    grille.activerModeTorique();

    // Utilise les règles du jeu de la vie de Conway.
    RegleConway regle;
    Simulation simulation(std::move(grille), regle, limite);

    // La simulation décide si un autre pas est possible, comme dans le mode graphique.
    while (simulation.etat() == Simulation::Etat::EnCours) {
        // Attend une demi-seconde avant de calculer la génération suivante.
        std::this_thread::sleep_for(delai);
        simulation.avancer();

        // Enregistre la génération calculée dans le fichier fourni.
        ecrireGrille(nomFichier, simulation.grille());

        // Efface le terminal et replace le curseur en haut à gauche.
        std::cout << "\x1B[2J\x1B[H";

        std::cout << "Generation " << simulation.generation() << '\n';
        afficherGrille(simulation.grille());
    }
}
