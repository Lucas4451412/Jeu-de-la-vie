#include "LancementMode.h"

#include <charconv>
#include <exception>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>

#include "Affichage.h"
#include "FabriqueAffichage.h"
#include "MenuConfiguration.h"
#include "GenerateurGrille.h"
#include "LectureFichier.h"
#include "RegleEvolution.h"
#include "SauvegardeSimulation.h"
#include "Simulation.h"

int LancerJeu::executer(int argc, char* argv[], const FabriqueAffichage& fabrique) {
    try {
        ParametresSimulation params = lireOptions(argc, argv);
        if (params.aide) {
            afficherAide();
            return 0;
        }
        if (params.ouvrirMenu) {
            auto menu = fabrique.creerMenu();
            if (!menu->configurer(params)) { return 0; } // Le user a quitté depuis le menu
        }

        // En mode « tous », la console démarre après la fermeture de la fenêtre.
        if (params.mode == "tous" || params.mode == "graphique") {
            auto affichage = fabrique.creer("graphique");
            lancerAvecAffichage(*affichage, params, "graphique");
        }
        if (params.mode == "tous" || params.mode == "console") {
            auto affichage = fabrique.creer("console");
            lancerAvecAffichage(*affichage, params, "console");
        }
        if (params.ouvrirMenu) {
            std::cout << "\nAppuie sur Entree pour fermer la fenetre...";
            std::cin.get();
        }
    } catch (const std::exception& erreur) {
        // Les erreurs d'arguments, de lecture ou de simulation remontent jusqu'ici.
        std::cerr << erreur.what() << '\n';
        return 1;
    }
    return 0;
}

std::unique_ptr<RegleEvolution> LancerJeu::preparerRegle(const std::string& nomRegle) {
    if (nomRegle == "conway") {
        return std::make_unique<RegleConway>();
    }
    if (nomRegle == "highlife") {
        return std::make_unique<ReglePersonnalisee>(ReglePersonnalisee::highLife());
    }
    if (nomRegle == "daynight") {
        return std::make_unique<ReglePersonnalisee>(ReglePersonnalisee::dayAndNight());
    }
    throw std::invalid_argument("Règle inconnue.");
}

Grille LancerJeu::preparerGrille(const ParametresSimulation& params) {
    switch (params.sourceGrille) {
        case SourceGrille::Fichier:
            return lireGrille(params.fichierGrille);

        case SourceGrille::Aleatoire:
            return GenerateurGrille::creerAleatoire(
                params.largeur, params.hauteur, params.densiteVivantes, params.densiteObstacles
            );

        case SourceGrille::Vide:
            return GenerateurGrille::creerVide(params.largeur, params.hauteur);
    }
    throw std::logic_error("Source de grille inconnue.");
}

void LancerJeu::lancerAvecAffichage(Affichage& affichage, const ParametresSimulation& params, const std::string& suffixeSauvegarde) {
    Grille grille = preparerGrille(params);
    grille.activerModeTorique(params.torique);

    // La simulation garde une référence vers regle, créée avant elle dans cette fonction.
    auto regle = preparerRegle(params.nomRegle);
    // std::move transmet le tableau de grille à la simulation en évitant une copie supplémentaire.
    Simulation simulation(std::move(grille), *regle, params.limiteIterations);
    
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
        params.ouvrirMenu = true;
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
    bool sourceDefinie = false;
    bool limiteFournie = false;

    for (int i = 2; i < argc; i++) {
        const std::string argument = argv[i];
        if (argument == "--regle") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Indique le nom de la règle après --regle.");
            }
            params.nomRegle = argv[++i];
        } 
        else if (argument == "--iterations") {
            if (limiteFournie || i + 1 >= argc) {
                throw std::invalid_argument("Indique une seule limite entière après --iterations.");
            }
            // L'argument suivant est la valeur de l'option. On le consomme dans ce tour.
            ++i;
            params.limiteIterations = lireEntierPositif(argv[i], "la limite", true);
            limiteFournie = true;
        } 
        else if (argument == "--torique") {
            params.torique = true;
        } 
        else if (argument == "--no-save") {
            params.sauvegarderIterations = false;
        } 
        else if (argument == "--random") {
            if (sourceDefinie || i + 2 >= argc) {
                throw std::invalid_argument("Usage : --random <largeur> <hauteur> [densite]");
            }
            params.sourceGrille = SourceGrille::Aleatoire;
            params.largeur = lireEntierPositif(argv[++i], "la largeur");
            params.hauteur = lireEntierPositif(argv[++i], "la hauteur");
            sourceDefinie = true;

            // Densité optionnelle juste après la hauteur (si l'argument suivant ne commence pas par '-')
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                params.densiteVivantes = lireDensite(argv[++i]);
            }
        } 
        else if (argument == "--vide") {
            if (sourceDefinie || i + 2 >= argc) {
                throw std::invalid_argument("Usage : --vide <largeur> <hauteur>");
            }
            params.sourceGrille = SourceGrille::Vide;
            params.largeur = lireEntierPositif(argv[++i], "la largeur");
            params.hauteur = lireEntierPositif(argv[++i], "la hauteur");
            sourceDefinie = true;
        }
        else if (argument == "--menu") {
            params.ouvrirMenu = true;
        } 
        else if (argument[0] == '-') {
            throw std::invalid_argument("Option inconnue : " + argument + ". Utilise --help pour l'aide.");
        }
        else if (sourceDefinie) {
            throw std::invalid_argument("Une seule source de grille est autorisée (fichier, --random ou --vide).");
        } 
        else {
            params.sourceGrille = SourceGrille::Fichier;
            params.fichierGrille = argument;
            sourceDefinie = true;
        }
    }
    return params;
}

int LancerJeu::lireEntierPositif(const std::string& texte, const std::string& nomParametre, bool autoriserZero) {
    int valeur = 0;
    // from_chars lit les caractères entre le début du texte et la borne de fin exclue.
    const char* debut = texte.data();
    const char* fin = debut + texte.size();
    const auto conversion = std::from_chars(debut, fin, valeur);
    // La lecture doit réussir et atteindre la fin. Ainsi, «12abc» est refusé.
    const bool nombreComplet = conversion.ec == std::errc{} && conversion.ptr == fin;
    const int minimum = autoriserZero ? 0 : 1;
    if (!nombreComplet || valeur < minimum) {
        throw std::invalid_argument("Valeur invalide pour " + nomParametre + ".");
    }
    return valeur;
}

double LancerJeu::lireDensite(const std::string& texte) {
    try {
        std::size_t pos = 0;
        const double valeur = std::stod(texte, &pos);
        if (pos != texte.size() || valeur < 0.0 || valeur > 1.0) {
            throw std::invalid_argument("La densité doit être un nombre entre 0.0 et 1.0.");
        }
        return valeur;
    } catch (const std::invalid_argument&) {
        throw;
    } catch (const std::exception&) {
        throw std::invalid_argument("La densité doit être un nombre entre 0.0 et 1.0.");
    }
}

void LancerJeu::afficherAide() {
    std::cout << "Usage : app [graphique|console|tous] [SOURCE] [OPTIONS]\n\n"
              << "Sources de grille (une seule au choix, défaut : grilles/grille.txt) :\n"
              << "  <fichier>                     Charge une grille depuis un fichier\n"
              << "  --random <L> <H> [densite]    Génère une grille aléatoire (densité défaut: 0.3)\n"
              << "  --vide <L> <H>                Génère une grille vierge (idéal pour éditer en graphique)\n\n"
              << "Options :\n"
              << "  --regle <STR>                 Change la règle de transition (conway, highlife, daynight)\n"
              << "  --iterations <N>              Limite de générations (défaut: " << limiteParDefaut << ")\n"
              << "  --torique                     Relie les bords opposés de la grille\n"
              << "  --no-save                     Désactive l'enregistrement dans out/\n";
}
