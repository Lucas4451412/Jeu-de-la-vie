#include "Grille.h"
#include "RegleEvolution.h"
#include "Simulation.h"
#include "lecture_fichier.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

namespace {

// Chaque chaîne représente une ligne. V indique un obstacle vivant et M un obstacle mort.
using EtatGrille = std::vector<std::string>;

const RegleConway conway;

void exiger(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Exception, typename Action>
void verifierException(const Action& action, const std::string& contexte) {
    try {
        action();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error(contexte + " : exception attendue");
}

Grille creerGrille(const EtatGrille& etat) {
    Grille grille(static_cast<int>(etat.front().size()), static_cast<int>(etat.size()));
    for (int ligne = 0; ligne < grille.gethauteur(); ++ligne) {
        exiger(etat[ligne].size() == etat.front().size(), "Grille de test non rectangulaire");
        for (int colonne = 0; colonne < grille.getlargeur(); ++colonne) {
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

EtatGrille lireEtat(const Grille& grille) {
    EtatGrille etat(grille.gethauteur(), std::string(grille.getlargeur(), '0'));
    for (int ligne = 0; ligne < grille.gethauteur(); ++ligne) {
        for (int colonne = 0; colonne < grille.getlargeur(); ++colonne) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            if (cellule.estObstacle()) {
                etat[ligne][colonne] = cellule.estVivante() ? 'V' : 'M';
            } else {
                etat[ligne][colonne] = cellule.estVivante() ? '1' : '0';
            }
        }
    }
    return etat;
}

void verifierGrille(const Grille& grille, const EtatGrille& attendue, const std::string& contexte) {
    const EtatGrille observee = lireEtat(grille);
    exiger(observee.size() == attendue.size(), contexte + " : hauteur incorrecte");
    for (std::size_t ligne = 0; ligne < attendue.size(); ++ligne) {
        exiger(observee[ligne].size() == attendue[ligne].size(), contexte + " : largeur incorrecte");
        for (std::size_t colonne = 0; colonne < attendue[ligne].size(); ++colonne) {
            const char attendu = attendue[ligne][colonne];
            const char observe = observee[ligne][colonne];
            if (attendu != observe) {
                throw std::runtime_error(contexte + " : case (" + std::to_string(ligne)
                                         + ", " + std::to_string(colonne) + "), attendu "
                                         + attendu + ", obtenu " + observe);
            }
        }
    }
}

void verifierEvolution(Grille grille, const EtatGrille& grilleAttendue, unsigned int iterations,
                       const std::string& contexte, unsigned int travailleurs = 1) {
    for (unsigned int iteration = 0; iteration < iterations; ++iteration) {
        grille.evoluer(conway, travailleurs);
    }
    verifierGrille(grille, grilleAttendue, contexte + " après " + std::to_string(iterations)
                   + " génération(s)");
}

const EtatGrille clignotantHorizontal = {"00000", "00000", "01110", "00000", "00000"};
const EtatGrille clignotantVertical = {"00000", "00100", "00100", "00100", "00000"};
const EtatGrille blocStable = {"0000", "0110", "0110", "0000"};

void testerMotifsConway() {
    const Grille clignotant = creerGrille(clignotantHorizontal);
    verifierEvolution(clignotant, clignotantHorizontal, 0, "Clignotant");
    verifierEvolution(clignotant, clignotantVertical, 1, "Clignotant");
    verifierEvolution(clignotant, clignotantHorizontal, 2, "Clignotant");
    verifierEvolution(clignotant, clignotantVertical, 17, "Clignotant", 3);

    Grille bloc = creerGrille(blocStable);
    verifierEvolution(bloc, blocStable, 30, "Bloc stable");
    exiger(!bloc.evoluer(conway, 2), "Le bloc doit être signalé comme inchangé");
}

class RegleSansVoisin final : public RegleEvolution {
public:
    bool determinerEtatSuivant(bool, int voisinsVivants) const override {
        return voisinsVivants == 0;
    }
};

void testerBordsEtTore() {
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

    Grille petitTore = creerGrille({"11", "10"});
    petitTore.activerModeTorique();
    verifierEvolution(petitTore, {"11", "11"}, 1, "Tore de 2 x 2", 8);
    verifierEvolution(petitTore, {"11", "11"}, 5, "Voisins distincts en tore de 2 x 2");
}

void testerObstacles() {
    const EtatGrille etat = {"0000000", "00VM000", "0011000", "0000000", "000000V"};
    Grille grille = creerGrille(etat);
    exiger(!grille.definirVie(1, 2, false), "Modification d'un obstacle vivant");
    exiger(!grille.definirVie(1, 3, true), "Modification d'un obstacle mort");
    exiger(!grille.definirVie(-1, 0, true), "Modification hors grille");
    exiger(!grille.definirObstacle(0, 7, true), "Obstacle hors grille");
    verifierEvolution(grille, etat, 1, "Les obstacles gardent leur état et le vivant compte comme voisin");
    verifierEvolution(grille, etat, 8, "Les obstacles restent en place", 3);

    exiger(grille.definirObstacle(1, 3, false), "Retrait d'un obstacle");
    verifierEvolution(grille, {"0000000", "00V1000", "0011000", "0000000", "000000V"},
                      1, "Naissance après le retrait d'un obstacle mort");
}

void testerEvolutionParallele() {
    Grille sequentielle = creerGrille({
        "010000", "00100V", "111000", "000M00", "000010", "100000", "010100"
    });
    sequentielle.activerModeTorique();
    Grille parallele = sequentielle;
    for (int generation = 1; generation <= 15; ++generation) {
        const bool changementSequentiel = sequentielle.evoluer(conway);
        const bool changementParallele = parallele.evoluer(conway, 3);
        const std::string contexte = "Évolution parallèle à la génération " + std::to_string(generation);
        exiger(changementSequentiel == changementParallele, contexte + " : signalement du changement");
        verifierGrille(parallele, lireEtat(sequentielle), contexte);
    }
}

class ErreurEvolution final : public std::runtime_error {
public:
    ErreurEvolution() : std::runtime_error("Règle interrompue sur une cellule vivante") {}
};

class RegleInterrompue final : public RegleEvolution {
public:
    bool determinerEtatSuivant(bool vivante, int) const override {
        if (vivante && std::this_thread::get_id() != appelant) {
            throw ErreurEvolution{};
        }
        return !vivante;
    }

private:
    const std::thread::id appelant = std::this_thread::get_id();
};

void testerErreurEvolutionParallele() {
    const EtatGrille etat = {"0100", "0010", "0001", "1000", "0110"};
    Grille grille = creerGrille(etat);
    const RegleInterrompue regle;
    verifierException<ErreurEvolution>([&] { grille.evoluer(regle, 3); }, "Erreur d'un travailleur");
    verifierGrille(grille, etat, "Grille intacte après l'erreur d'un travailleur");
    exiger(grille.evoluer(conway, 3), "La reprise après l'erreur signale le changement");
    verifierGrille(grille, {"0000", "0010", "0000", "0110", "0100"}, "Reprise après l'erreur");
}

class FichierTemporaire {
public:
    FichierTemporaire() {
        const auto dossierParent = std::filesystem::temp_directory_path();
        const auto instant = std::chrono::steady_clock::now().time_since_epoch().count();
        for (int tentative = 0; tentative < 100; ++tentative) {
            auto dossier = dossierParent / ("jeu-de-la-vie-test-" + std::to_string(instant)
                                            + "-" + std::to_string(tentative));
            auto fichier = dossier / "grille.txt";
            if (std::filesystem::create_directory(dossier)) {
                dossier_ = std::move(dossier);
                fichier_ = std::move(fichier);
                return;
            }
        }
        throw std::runtime_error("Création du dossier temporaire des tests");
    }

    FichierTemporaire(const FichierTemporaire&) = delete;
    FichierTemporaire& operator=(const FichierTemporaire&) = delete;

    ~FichierTemporaire() {
        std::error_code erreur;
        std::filesystem::remove(fichier_, erreur);
        std::filesystem::remove(dossier_, erreur);
    }

    std::string chemin() const {
        return fichier_.string();
    }

    void ecrire(const std::string& contenu) const {
        std::ofstream fichier(fichier_);
        fichier << contenu;
        fichier.close();
        exiger(static_cast<bool>(fichier), "Écriture du fichier temporaire des tests");
    }

private:
    std::filesystem::path dossier_;
    std::filesystem::path fichier_;
};

void testerFichiers() {
    const FichierTemporaire fichier;
    const auto lire = [&] { return lireGrille(fichier.chemin()); };
    verifierException<std::runtime_error>(lire, "Fichier absent");

    fichier.ecrire("2 5\n0 1 0 1 1\n1 0 0 0 1\n");
    verifierGrille(lire(), {"01011", "10001"}, "Lecture d'une grille rectangulaire");

    const EtatGrille etat = {"011", "101", "001", "110"};
    ecrireGrille(fichier.chemin(), creerGrille(etat));
    verifierGrille(lire(), etat, "Relecture d'une grille enregistrée");

    fichier.ecrire("0 3\n");
    verifierException<std::runtime_error>(lire, "Dimension nulle");
    fichier.ecrire("trois 3\n");
    verifierException<std::runtime_error>(lire, "Dimensions illisibles");
    fichier.ecrire("2 3\n1 0 0\n1 1\n");
    verifierException<std::runtime_error>(lire, "Grille tronquée");
    fichier.ecrire("2 3\n1 0 2\n0 1 0\n");
    verifierException<std::runtime_error>(lire, "Valeur autre que 0 ou 1");
}

void testerArretsSimulation() {
    Simulation stable(creerGrille(blocStable), conway, 1);
    stable.avancer();
    exiger(stable.etat() == Simulation::Etat::Stable && stable.generation() == 1,
           "Le bloc s'arrête après sa première génération sans changement");
    stable.avancer();
    exiger(stable.generation() == 1, "Une simulation stable ne continue pas");

    Simulation oscillante(creerGrille(clignotantHorizontal), conway, 2, 3);
    oscillante.avancer();
    exiger(oscillante.etat() == Simulation::Etat::EnCours, "Le clignotant continue avant la limite");
    oscillante.avancer();
    oscillante.avancer();
    exiger(oscillante.etat() == Simulation::Etat::LimiteAtteinte && oscillante.generation() == 2,
           "Le clignotant s'arrête après deux générations");
    verifierGrille(oscillante.grille(), clignotantHorizontal, "Clignotant à la limite");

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
    exiger(simulation.basculerCellule(1, 1), "Ajout d'une cellule durant une simulation stable");
    exiger(simulation.etat() == Simulation::Etat::EnCours && simulation.generation() == 1,
           "Une modification relance l'évolution à la génération courante");
    simulation.basculerModeTorique();
    exiger(simulation.basculerObstacle(1, 1), "Ajout d'un obstacle dans la simulation");
    verifierGrille(simulation.grille(), {"000", "0V0", "000"}, "Cellule devenue obstacle");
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
    exiger(!simulation.placerMotif(Simulation::Motif::Bloc, 3, 3), "Bloc sur un obstacle");
    verifierGrille(simulation.grille(), etat, "La grille reste intacte après le refus sur un obstacle");
    exiger(!simulation.placerMotif(Simulation::Motif::Clignotant, 3, 4), "Clignotant hors grille");
    verifierGrille(simulation.grille(), etat, "La grille reste intacte après le refus hors grille");

    exiger(simulation.placerMotif(Simulation::Motif::Planeur, 0, 0), "Pose du planeur");
    exiger(simulation.placerMotif(Simulation::Motif::Clignotant, 3, 1), "Pose du clignotant");
    exiger(simulation.placerMotif(Simulation::Motif::Bloc, 0, 4), "Pose du bloc");
    verifierGrille(simulation.grille(), {"M10011", "001011", "111000", "011100", "0000M0"},
                   "Placement des motifs aux coordonnées demandées");
}

} // namespace

int main() {
    try {
        testerMotifsConway();
        testerBordsEtTore();
        testerObstacles();
        testerEvolutionParallele();
        testerErreurEvolutionParallele();
        testerFichiers();
        testerArretsSimulation();
        testerRepriseSimulation();
        testerPlacementMotifs();
        std::cout << "Tous les tests du Jeu de la vie ont réussi.\n";
    } catch (const std::exception& erreur) {
        std::cerr << "Échec d'un test du Jeu de la vie : " << erreur.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
