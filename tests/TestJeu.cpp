#include "Grille.h"
#include "RegleEvolution.h"
#include "Simulation.h"
#include "LectureFichier.h"

#include <chrono>      // Horloge utilisée pour nommer le dossier temporaire.
#include <cstdlib>
#include <filesystem> // Création et nettoyage du dossier temporaire.
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace {

// Un test prépare une grille, l'utilise avec le vrai moteur et compare les cases obtenues.
// Chaque chaîne représente une ligne et chaque caractère représente une case.
// 0 et 1 désignent les cases ordinaires. V et M désignent les obstacles vivant et mort.
using EtatGrille = std::vector<std::string>;

// La règle vit pendant toute la suite. Les simulations la conservent par référence.
const RegleConway conway;

// Le premier échec interrompt la suite et transmet son contexte au point d’entrée.
void exiger(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

// Prépare une grille du moteur et fixe l’état des cellules avant de figer les obstacles.
Grille creerGrille(const EtatGrille& etat) {
    exiger(!etat.empty(), "Grille de test vide");
    const int hauteur = static_cast<int>(etat.size());
    const int largeur = static_cast<int>(etat.front().size());
    Grille grille(largeur, hauteur);
    for (int ligne = 0; ligne < hauteur; ++ligne) {
        exiger(etat[ligne].size() == etat.front().size(), "Grille de test non rectangulaire");
        for (int colonne = 0; colonne < largeur; ++colonne) {
            const char valeur = etat[ligne][colonne];
            if (valeur == '1' || valeur == 'V') {
                exiger(grille.definirVie(ligne, colonne, true), "Initialisation d'une cellule vivante");
            }
            if (valeur == 'V' || valeur == 'M') {
                exiger(grille.definirObstacle(ligne, colonne, true), "Initialisation d'un obstacle");
            }
        }
    }
    return grille;
}

// Convertit les états réels dans le même format que les grilles attendues.
EtatGrille lireEtat(const Grille& grille) {
    const int hauteur = grille.getHauteur();
    const int largeur = grille.getLargeur();
    EtatGrille etat(hauteur, std::string(largeur, '0'));
    for (int ligne = 0; ligne < hauteur; ++ligne) {
        for (int colonne = 0; colonne < largeur; ++colonne) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            const bool vivante = cellule.estVivante();
            const bool obstacle = cellule.estObstacle();

            // La case ordinaire morte garde le 0 placé à la construction.
            if (obstacle && vivante) {
                etat[ligne][colonne] = 'V';
            } else if (obstacle) {
                etat[ligne][colonne] = 'M';
            } else if (vivante) {
                etat[ligne][colonne] = '1';
            }
        }
    }
    return etat;
}

// Vérifie les dimensions avant de comparer les cases et localise le premier écart.
void verifierGrille(const Grille& grille, const EtatGrille& attendue, const std::string& contexte) {
    const EtatGrille observee = lireEtat(grille);
    exiger(observee.size() == attendue.size(), contexte + " : hauteur incorrecte");
    for (std::size_t ligne = 0; ligne < attendue.size(); ++ligne) {
        exiger(observee[ligne].size() == attendue[ligne].size(), contexte + " : largeur incorrecte");
        for (std::size_t colonne = 0; colonne < attendue[ligne].size(); ++colonne) {
            const char attendu = attendue[ligne][colonne];
            const char observe = observee[ligne][colonne];
            if (attendu != observe) {
                const std::string position = "(" + std::to_string(ligne)
                                             + ", " + std::to_string(colonne) + ")";
                throw std::runtime_error(contexte + " : case " + position + ", attendu "
                                         + attendu + ", obtenu " + observe);
            }
        }
    }
}

// Applique exactement le nombre de générations demandé, puis compare tous les états des cases.
void verifierEvolution(const Grille& grilleDepart, const EtatGrille& grilleAttendue,
                       unsigned int iterations, const std::string& contexte) {
    // La copie permet aux différents essais de repartir des mêmes cellules.
    Grille grille = grilleDepart;
    for (unsigned int iteration = 0; iteration < iterations; ++iteration) {
        grille.evoluer(conway);
    }
    const std::string description = contexte + " après " + std::to_string(iterations) + " génération(s)";
    verifierGrille(grille, grilleAttendue, description);
}

// Les matrices attendues sont écrites à la main pour servir de références au moteur.
const EtatGrille clignotantHorizontal = {
    "00000",
    "00000",
    "01110",
    "00000",
    "00000"
};

const EtatGrille clignotantVertical = {
    "00000",
    "00100",
    "00100",
    "00100",
    "00000"
};

const EtatGrille blocStable = {
    "0000",
    "0110",
    "0110",
    "0000"
};

void testerMotifsConway() {
    // Le premier scénario commence par trois cases vivantes sur la ligne du milieu.
    const Grille clignotant = creerGrille(clignotantHorizontal);
    verifierEvolution(clignotant, clignotantVertical, 1, "Clignotant");

    // Avec zéro génération, le résultat attendu est la grille de départ.
    verifierEvolution(clignotant, clignotantHorizontal, 0, "Clignotant");
    // Après deux générations, le clignotant a retrouvé son orientation horizontale.
    verifierEvolution(clignotant, clignotantHorizontal, 2, "Clignotant");
    // Après un nombre impair de générations, il est vertical.
    verifierEvolution(clignotant, clignotantVertical, 17, "Clignotant");

    // Le bloc reste stable. Le booléen renvoyé indique si une case a changé.
    Grille bloc = creerGrille(blocStable);
    verifierEvolution(bloc, blocStable, 30, "Bloc stable");
    const bool blocAChange = bloc.evoluer(conway);
    exiger(!blocAChange, "Le bloc doit être signalé comme inchangé");
}

// Cette règle rend observable le décompte des voisines sur un plateau d’une seule case.
class RegleSansVoisin final : public RegleEvolution {
public:
    bool determinerEtatSuivant(bool, int voisinsVivants) const override {
        return voisinsVivants == 0;
    }
};

void testerBordsEtTore() {
    // Le même motif en haut du rectangle permet d’observer l’effet du raccordement sur le bord opposé.
    Grille bord = creerGrille({"01110", "00000", "00000"});
    verifierEvolution(bord, {"00100", "00100", "00000"}, 1, "Bord d'une grille rectangulaire");
    bord.activerModeTorique();
    verifierEvolution(bord, {"00100", "00100", "00100"}, 1, "Jonction des bords haut et bas");

    Grille jonction = creerGrille({"00000", "11001", "00000"});
    jonction.activerModeTorique();
    verifierEvolution(jonction, {"10000", "10000", "10000"}, 1, "Jonction des bords gauche et droit");

    Grille caseUnique = creerGrille({"1"});
    caseUnique.activerModeTorique();
    verifierEvolution(caseUnique, {"0"}, 1, "Tore de 1 x 1");
    caseUnique.evoluer(RegleSansVoisin{});
    verifierGrille(caseUnique, {"1"}, "L'unique cellule vivante du tore a zéro voisin");

    // Sur deux cases, plusieurs directions mènent à la même voisine. Elle doit compter une seule fois.
    Grille petitTore = creerGrille({"11", "10"});
    petitTore.activerModeTorique();
    verifierEvolution(petitTore, {"11", "11"}, 1, "Tore de 2 x 2");
    verifierEvolution(petitTore, {"11", "11"}, 5, "Voisins distincts en tore de 2 x 2");
}

void testerObstacles() {
    // Au centre, l’obstacle vivant aide les cases ordinaires à survivre et l’obstacle mort reste figé.
    // À l’écart, un obstacle vivant conserve son état malgré l’absence de voisines.
    const EtatGrille etat = {"0000000", "00VM000", "0011000", "0000000", "000000V"};
    Grille grille = creerGrille(etat);
    exiger(!grille.definirVie(1, 2, false), "Modification d'un obstacle vivant");
    exiger(!grille.definirVie(1, 3, true), "Modification d'un obstacle mort");
    exiger(!grille.definirVie(-1, 0, true), "Modification hors grille");
    exiger(!grille.definirObstacle(0, 7, true), "Obstacle hors grille");
    verifierEvolution(grille, etat, 1, "Les obstacles gardent leur état et le vivant compte comme voisin");
    verifierEvolution(grille, etat, 8, "Les obstacles restent en place");

    // La levée de la protection rend possible la naissance avec les mêmes voisines.
    exiger(grille.definirObstacle(1, 3, false), "Retrait d'un obstacle");
    verifierEvolution(grille, {"0000000", "00V1000", "0011000", "0000000", "000000V"},
                      1, "Naissance après le retrait d'un obstacle mort");
}

// Les scénarios suivants utilisent le même contrôle pour les exceptions attendues.
// L'appel donne le type attendu. Le compilateur déduit le type de l'action à exécuter.
template <typename Exception, typename Action>
void verifierException(const Action& action, const std::string& contexte) {
    try {
        action();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error(contexte + " : exception attendue");
}

void testerArretsSimulation() {
    // Le bloc se stabilise au moment où la limite est atteinte. Le statut Stable a priorité.
    Simulation stable(creerGrille(blocStable), conway, 1);
    stable.avancer();
    exiger(stable.etat() == Simulation::Etat::Stable && stable.generation() == 1,
           "Le bloc s'arrête après sa première génération sans changement");
    stable.avancer();
    exiger(stable.generation() == 1, "Une simulation stable ne continue pas");

    // Le clignotant change à chaque génération, ce qui permet d’atteindre la limite.
    Simulation oscillante(creerGrille(clignotantHorizontal), conway, 2);
    oscillante.avancer();
    exiger(oscillante.etat() == Simulation::Etat::EnCours, "Le clignotant continue avant la limite");
    oscillante.avancer();
    oscillante.avancer();
    exiger(oscillante.etat() == Simulation::Etat::LimiteAtteinte && oscillante.generation() == 2,
           "Le clignotant s'arrête après deux générations");
    verifierGrille(oscillante.grille(), clignotantHorizontal, "Clignotant à la limite");

    // La limite 0 est valide. Une limite négative provoque une exception à la construction.
    Simulation limiteNulle(creerGrille(clignotantHorizontal), conway, 0);
    limiteNulle.avancer();
    exiger(limiteNulle.etat() == Simulation::Etat::LimiteAtteinte && limiteNulle.generation() == 0,
           "Une limite de zéro arrête la simulation dès le départ");
    verifierGrille(limiteNulle.grille(), clignotantHorizontal, "Clignotant sans génération");
    verifierException<std::invalid_argument>(
        [] { Simulation invalide(creerGrille(clignotantHorizontal), conway, -1); }, "Limite négative");
}

void testerRepriseSimulation() {
    const EtatGrille etat = {"000", "000", "000"};
    Simulation simulation(creerGrille(etat), conway, 4);
    simulation.avancer();
    exiger(simulation.etat() == Simulation::Etat::Stable, "La grille vide devient stable");
    simulation.avancer();
    exiger(simulation.generation() == 1, "Une grille stable s'arrête avant la limite");
    // La modification réactive la simulation à la génération courante.
    exiger(simulation.basculerCellule(1, 1), "Ajout d'une cellule durant une simulation stable");
    exiger(simulation.etat() == Simulation::Etat::EnCours && simulation.generation() == 1,
           "Une modification relance l'évolution à la génération courante");
    simulation.basculerModeTorique();
    exiger(simulation.basculerObstacle(1, 1), "Ajout d'un obstacle dans la simulation");
    verifierGrille(simulation.grille(), {"000", "0V0", "000"}, "Cellule devenue obstacle");
    // Le redémarrage restaure les cases mémorisées et conserve le mode de voisinage choisi.
    simulation.redemarrer();
    exiger(simulation.generation() == 0 && simulation.etat() == Simulation::Etat::EnCours,
           "Redémarrage à la génération initiale");
    exiger(simulation.grille().estTorique(), "Le redémarrage conserve le mode torique");
    verifierGrille(simulation.grille(), etat, "Redémarrage avec la grille initiale");
}

void testerPlacementMotifs() {
    const EtatGrille etat = {"M00000", "000000", "000000", "000000", "0000M0"};
    Simulation simulation(creerGrille(etat), conway, 10);
    simulation.basculerModeTorique();
    // L’obstacle sur la dernière case du bloc permet de détecter une pose partielle.
    exiger(!simulation.placerMotif(Simulation::Motif::Bloc, 3, 3), "Bloc sur un obstacle");
    verifierGrille(simulation.grille(), etat, "La grille reste intacte après le refus sur un obstacle");
    exiger(!simulation.placerMotif(Simulation::Motif::Clignotant, 3, 4), "Clignotant hors grille");
    verifierGrille(simulation.grille(), etat, "La grille reste intacte après le refus hors grille");

    // La première case du planeur est vide dans le motif et peut contenir un obstacle.
    exiger(simulation.placerMotif(Simulation::Motif::Planeur, 0, 0), "Pose du planeur");
    exiger(simulation.placerMotif(Simulation::Motif::Clignotant, 3, 1), "Pose du clignotant");
    exiger(simulation.placerMotif(Simulation::Motif::Bloc, 0, 4), "Pose du bloc");
    verifierGrille(simulation.grille(), {"M10011", "001011", "111000", "011100", "0000M0"},
                   "Placement des motifs aux coordonnées demandées");
}

// Le dossier réservé à cette série de tests isole la grille temporaire des données du projet.
class FichierTemporaire {
public:
    FichierTemporaire() {
        const std::filesystem::path dossierParent = std::filesystem::temp_directory_path();
        const auto instant = std::chrono::steady_clock::now().time_since_epoch().count();
        const std::string prefixe = "jeu-de-la-vie-test-" + std::to_string(instant) + "-";

        // La création du dossier réserve ce nom. Si le dossier existe déjà, le suffixe change.
        for (int tentative = 0; tentative < 100; ++tentative) {
            const std::string nomDossier = prefixe + std::to_string(tentative);
            std::filesystem::path dossier = dossierParent / nomDossier;
            std::filesystem::path fichier = dossier / "grille.txt";
            if (std::filesystem::create_directory(dossier)) {
                // Les chemins préparés sont transférés après la réservation du dossier.
                cheminDossier = std::move(dossier);
                cheminFichier = std::move(fichier);
                return;
            }
        }
        throw std::runtime_error("Création du dossier temporaire des tests");
    }

    // Le même dossier a un seul propriétaire chargé de le supprimer.
    FichierTemporaire(const FichierTemporaire&) = delete;
    FichierTemporaire& operator=(const FichierTemporaire&) = delete;

    // La fin de portée déclenche aussi le nettoyage si une assertion lève une exception.
    ~FichierTemporaire() {
        std::error_code erreur;
        std::filesystem::remove(cheminFichier, erreur);
        std::filesystem::remove(cheminDossier, erreur);
    }

    std::string chemin() const {
        return cheminFichier.string();
    }

    void ecrire(const std::string& contenu) const {
        std::ofstream sortie(cheminFichier);
        sortie << contenu;
        sortie.close();
        exiger(!sortie.fail(), "Écriture du fichier temporaire des tests");
    }

private:
    std::filesystem::path cheminDossier;
    std::filesystem::path cheminFichier;
};

void testerFichiers() {
    const FichierTemporaire fichier;
    const std::string chemin = fichier.chemin();
    const auto lire = [&chemin] {
        return lireGrille(chemin);
    };
    // Seul le dossier a été créé. Cet essai exerce l’échec d’ouverture du fichier.
    verifierException<std::runtime_error>(lire, "Fichier absent");

    // Le format indique la hauteur en premier. Un rectangle révèle une inversion des dimensions.
    fichier.ecrire("2 5\n0 1 0 1 1\n1 0 0 0 1\n");
    verifierGrille(lire(), {"01011", "10001"}, "Lecture d'une grille rectangulaire");

    const EtatGrille etat = {"011", "101", "001", "110"};
    // Le moteur écrit la grille et le lecteur du projet la recharge.
    const Grille grille = creerGrille(etat);
    ecrireGrille(chemin, grille);
    verifierGrille(lire(), etat, "Relecture d'une grille enregistrée");

    // Ces entrées exercent quatre erreurs du lecteur, avec le même fichier temporaire.
    fichier.ecrire("0 3\n");
    verifierException<std::runtime_error>(lire, "Dimension nulle");
    fichier.ecrire("trois 3\n");
    verifierException<std::runtime_error>(lire, "Dimensions illisibles");
    fichier.ecrire("2 3\n1 0 0\n1 1\n");
    verifierException<std::runtime_error>(lire, "Grille tronquée");
    fichier.ecrire("2 3\n1 0 2\n0 1 0\n");
    verifierException<std::runtime_error>(lire, "Valeur autre que 0 ou 1");
}

// Une exception en cours de calcul doit laisser toute la grille intacte.
class RegleInterrompue final : public RegleEvolution {
public:
    bool determinerEtatSuivant(bool vivante, int) const override {
        if (vivante) {
            throw std::runtime_error("Règle interrompue sur une cellule vivante");
        }
        // Une case morte propose déjà un changement avant l'erreur.
        return true;
    }
};

void testerErreurEvolution() {
    const EtatGrille etat = {"0100", "0010", "0001", "1000", "0110"};
    Grille grille = creerGrille(etat);
    const RegleInterrompue regle;
    verifierException<std::runtime_error>([&grille, &regle] {
        grille.evoluer(regle);
    }, "Erreur pendant le calcul");
    verifierGrille(grille, etat, "Grille intacte après l'erreur");
    exiger(grille.evoluer(conway), "La reprise après l'erreur signale le changement");
    verifierGrille(grille, {"0000", "0010", "0000", "0110", "0100"}, "Reprise après l'erreur");
}

} // namespace

// Le code de sortie transmet le résultat de la suite à la commande make test.
int main() {
    try {
        testerMotifsConway();
        testerBordsEtTore();
        testerObstacles();
        testerArretsSimulation();
        testerRepriseSimulation();
        testerPlacementMotifs();
        testerFichiers();
        testerErreurEvolution();
        std::cout << "Tous les tests du Jeu de la vie ont réussi.\n";
    } catch (const std::exception& erreur) {
        std::cerr << "Échec d'un test du Jeu de la vie : " << erreur.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
