#include "LancementMode.h"

#include <charconv>
#include <exception>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>

#include "Affichage.h"
#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "LectureFichier.h"
#include "RegleEvolution.h"
#include "SauvegardeSimulation.h"
#include "Simulation.h"

int LancerJeu::executer(int argc, char* argv[]) {
    try {
        const ParametresSimulation params = lireOptions(argc, argv);
        if (params.aide) {
            afficherAide();
            return 0;
        }
        // En mode « tous », la console démarre après la fermeture de la fenêtre.
        if (params.mode == "tous" || params.mode == "graphique") {
            AffichageGraphique affichageGraphique;
            lancerAvecAffichage(affichageGraphique, params, "graphique");
        }
        if (params.mode == "tous" || params.mode == "console") {
            AffichageConsole affichageConsole;
            lancerAvecAffichage(affichageConsole, params, "console");
        }
    } catch (const std::exception& erreur) {
        // Les erreurs d'arguments, de lecture ou de simulation remontent jusqu'ici.
        std::cerr << erreur.what() << '\n';
        return 1;
    }
    return 0;
}

void LancerJeu::lancerAvecAffichage(Affichage& affichage, const ParametresSimulation& params, const std::string& suffixeSauvegarde) {
    Grille grille = lireGrille(params.fichierGrille);
    grille.activerModeTorique(params.torique);

    RegleConway regle;
    // La simulation garde une référence vers regle, créée avant elle dans cette fonction.
    // std::move transmet le tableau de grille à la simulation en évitant une copie supplémentaire.
    Simulation simulation(std::move(grille), regle, params.limiteIterations);
    
    std::optional<SauvegardeSimulation> enregistreur;
    if (params.sauvegarderIterations) {
        enregistreur.emplace(suffixeSauvegarde);
        simulation.ajouterObservateur(*enregistreur);
    }
    
    affichage.lancer(simulation);
}

ParametresSimulation LancerJeu::lireOptions(int argc, char* argv[]) {
    ParametresSimulation params;
    // argv[0] est le nom du programme. Le mode, s'il est donné, est dans argv[1].
    if (argc < 2) {
        return params;
    }

    const std::string mode = argv[1];
    if (mode == "--help" || mode == "-h") {
        params.aide = true;
        return params;
    }
    const bool modeReconnu = mode == "graphique" || mode == "console" || mode == "tous";
    if (!modeReconnu) {
        throw std::invalid_argument("Choisis graphique, console ou tous comme mode");
    }
    params.mode = mode;

    // Les arguments suivants peuvent préciser un fichier et une limite, dans les deux ordres.
    bool fichierFourni = false;
    bool limiteFournie = false;
    for (int i = 2; i < argc; i++) {
        const std::string argument = argv[i];
        if (argument == "--iterations") {
            if (limiteFournie || i + 1 >= argc) {
                throw std::invalid_argument("Indique une seule limite entière après --iterations.");
            }
            // L'argument suivant est la valeur de l'option. On le consomme dans ce tour.
            i++;
            params.limiteIterations = lireLimiteIterations(argv[i]);
            limiteFournie = true;
        } else if (argument == "--torique") {
            params.torique = true;
        } else if (argument == "--no-save") {
            params.sauvegarderIterations = false;
        } else if (fichierFourni) {
            throw std::invalid_argument("Indique un seul fichier de grille. Utilise --help pour l'aide.");
        } else {
            params.fichierGrille = argument;
            fichierFourni = true;
        }
    }
    return params;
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
    std::cout << "app [graphique|console|tous] [fichier] [--iterations N] [--torique] [--no-save]\n"
              << "Par défaut : grilles/grille.txt, limite de " << limiteParDefaut
              << " générations, grille bornée, sauvegarde dans le dossier out.\n";
}
