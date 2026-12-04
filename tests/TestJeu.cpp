#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Cellule.h"
#include "GenerateurGrille.h"
#include "Grille.h"
#include "LectureFichier.h"
#include "Motif.h"
#include "ObservateurSimulation.h"
#include "RegleEvolution.h"
#include "SauvegardeSimulation.h"
#include "Simulation.h"

namespace {

int testsReussis = 0;
int testsEchoues = 0;

void verifierCondition(bool condition, const char* expression, const char* fichier, int ligne) {
    if (condition) {
        ++testsReussis;
    } else {
        ++testsEchoues;
        std::cerr << "[ECHEC] " << fichier << ":" << ligne << " -> (" << expression << ")\n";
    }
}

#define VERIFIER(expr) verifierCondition(static_cast<bool>(expr), #expr, __FILE__, __LINE__)

#define VERIFIER_EXCEPTION(bloc, TypeException) \
    do { \
        bool exceptionLevee = false; \
        try { \
            bloc; \
        } catch (const TypeException&) { \
            exceptionLevee = true; \
        } catch (...) { \
        } \
        verifierCondition(exceptionLevee, "Exception " #TypeException " attendue", __FILE__, __LINE__); \
    } while (false)

// Petit observateur espion pour vérifier les notifications de Simulation sans toucher au disque.
class ObservateurEspion : public ObservateurSimulation {
public:
    int nombreNotifications = 0;
    int derniereGeneration = -1;

    void surMiseAJour(const Simulation& simulation) override {
        ++nombreNotifications;
        derniereGeneration = simulation.generation();
    }
};

// ============================================================================
// 1. TESTS BUSINESS (Cellule, Grille, Motif)
// ============================================================================
void testerBusiness() {
    // --- Cellule et Obstacles ---
    Cellule c;
    VERIFIER(!c.estVivante());
    VERIFIER(!c.estObstacle());

    c.definirObstacle(true);
    VERIFIER(c.estObstacle());
    // Une cellule figée refuse les changements d'état
    EtatVivante etatVivant;
    c.definirEtat(&etatVivant);
    VERIFIER(!c.estVivante());

    c.definirObstacle(false);
    c.definirEtat(&etatVivant);
    VERIFIER(c.estVivante());

    // --- Grille : bornée vs torique ---
    Grille grille(3, 3);
    VERIFIER(grille.getLargeur() == 3);
    VERIFIER(grille.getHauteur() == 3);
    VERIFIER(!grille.estTorique());
    VERIFIER_EXCEPTION(grille.getCellule(5, 5), std::out_of_range);

    // Clignotant horizontal au centre : (1,0), (1,1), (1,2)
    grille.definirVie(1, 0, true);
    grille.definirVie(1, 1, true);
    grille.definirVie(1, 2, true);

    RegleConway conway;
    VERIFIER(grille.evoluer(conway));
    // Doit devenir vertical : (0,1), (1,1), (2,1)
    VERIFIER(!grille.getCellule(1, 0).estVivante());
    VERIFIER(grille.getCellule(0, 1).estVivante());
    VERIFIER(grille.getCellule(1, 1).estVivante());
    VERIFIER(grille.getCellule(2, 1).estVivante());

    // Grille torique : un bloc 2x2 dans un coin traverse les bords si une cellule est à l'opposé
    Grille grilleTorique(4, 4);
    grilleTorique.activerModeTorique(true);
    // Trois cellules autour du coin (0,0) via les bords opposés : (0,3), (3,0), (3,3)
    grilleTorique.definirVie(0, 3, true);
    grilleTorique.definirVie(3, 0, true);
    grilleTorique.definirVie(3, 3, true);
    grilleTorique.evoluer(conway);
    VERIFIER(grilleTorique.getCellule(0, 0).estVivante());

    // --- Motif ---
    Motif bloc = Motif::bloc();
    VERIFIER(bloc.getLargeur() == 2);
    VERIFIER(bloc.getHauteur() == 2);
    VERIFIER(bloc.estVivante(0, 0));
    VERIFIER_EXCEPTION(Motif("Invalide", {}), std::invalid_argument);
    VERIFIER_EXCEPTION(Motif("Irregulier", {"10", "101"}), std::invalid_argument);
}

// ============================================================================
// 2. TESTS SERVICES (RegleEvolution, GenerateurGrille)
// ============================================================================
void testerServices() {
    // --- Règles d'évolution ---
    RegleConway conway;
    VERIFIER(!conway.determinerEtatSuivant(false, 2));
    VERIFIER(conway.determinerEtatSuivant(false, 3));
    VERIFIER(conway.determinerEtatSuivant(true, 2));
    VERIFIER(!conway.determinerEtatSuivant(true, 4));

    // HighLife (B36/S23) : naît aussi avec 6 voisins
    ReglePersonnalisee highLife = ReglePersonnalisee::highLife();
    VERIFIER(highLife.determinerEtatSuivant(false, 6));
    VERIFIER(!highLife.determinerEtatSuivant(false, 5));

    // --- Générateur de grilles ---
    Grille vide = GenerateurGrille::creerVide(5, 4);
    VERIFIER(vide.getLargeur() == 5 && vide.getHauteur() == 4);
    VERIFIER(!vide.getCellule(0, 0).estVivante());

    // Avec graine fixe (42), le résultat doit être 100% reproductible
    Grille alea1 = GenerateurGrille::creerAleatoire(10, 10, 0.5, 0.1, 42);
    Grille alea2 = GenerateurGrille::creerAleatoire(10, 10, 0.5, 0.1, 42);
    bool identiques = true;
    for (int l = 0; l < 10; ++l) {
        for (int c = 0; c < 10; ++c) {
            if (alea1.getCellule(l, c).estVivante() != alea2.getCellule(l, c).estVivante() ||
                alea1.getCellule(l, c).estObstacle() != alea2.getCellule(l, c).estObstacle()) {
                identiques = false;
            }
        }
    }
    VERIFIER(identiques);
    VERIFIER_EXCEPTION(GenerateurGrille::creerAleatoire(5, 5, 1.5), std::invalid_argument);
}

// ============================================================================
// 3. TESTS USE_CASE (Simulation, Motifs, Observateur)
// ============================================================================
void testerUseCase() {
    Grille grille = GenerateurGrille::creerVide(6, 6);
    RegleConway conway;
    Simulation sim(std::move(grille), conway, 10);

    ObservateurEspion espion;
    sim.ajouterObservateur(espion);
    // L'ajout notifie immédiatement la génération 0
    VERIFIER(espion.nombreNotifications == 1);
    VERIFIER(espion.derniereGeneration == 0);

    // Placement d'un bloc stable (2x2)
    VERIFIER(sim.placerMotif(Motif::bloc(), 1, 1));
    // Débordement refusé
    VERIFIER(!sim.placerMotif(Motif::bloc(), 5, 5));

    // Placement sur un obstacle refusé
    sim.basculerObstacle(4, 4);
    VERIFIER(!sim.placerMotif(Motif::bloc(), 3, 3));

    // Un pas sur un bloc stable passe immédiatement l'état à Stable
    sim.avancer();
    VERIFIER(sim.generation() == 1);
    VERIFIER(sim.etat() == Simulation::Etat::Stable);
    VERIFIER(espion.nombreNotifications == 2);

    // Redémarrage remet à la grille initiale (avant placement du bloc)
    sim.redemarrer();
    VERIFIER(sim.generation() == 0);
    VERIFIER(sim.etat() == Simulation::Etat::EnCours);
    VERIFIER(!sim.grille().getCellule(1, 1).estVivante());
}

// ============================================================================
// 4. TESTS PERSISTANCE (Lecture/Écriture avec obstacles + SauvegardeSimulation)
// ============================================================================
void testerPersistance() {
    const std::filesystem::path dossierTemp = std::filesystem::temp_directory_path() / "test_jeu_vie";
    std::filesystem::create_directories(dossierTemp);
    const std::filesystem::path fichierGrille = dossierTemp / "grille_test.txt";

    // Crée une grille avec les 4 états possibles (0, 1, 2, 3)
    Grille origine(2, 2);
    // (0,0) = 0 (morte)
    origine.definirVie(0, 1, true);       // (0,1) = 1 (vivante)
    origine.definirObstacle(1, 0, true);  // (1,0) = 2 (obstacle mort)
    origine.definirVie(1, 1, true);
    origine.definirObstacle(1, 1, true);  // (1,1) = 3 (obstacle vivant)

    ecrireGrille(fichierGrille.string(), origine);
    Grille relue = lireGrille(fichierGrille.string());

    VERIFIER(!relue.getCellule(0, 0).estVivante() && !relue.getCellule(0, 0).estObstacle());
    VERIFIER(relue.getCellule(0, 1).estVivante() && !relue.getCellule(0, 1).estObstacle());
    VERIFIER(!relue.getCellule(1, 0).estVivante() && relue.getCellule(1, 0).estObstacle());
    VERIFIER(relue.getCellule(1, 1).estVivante() && relue.getCellule(1, 1).estObstacle());

    // Test de SauvegardeSimulation en tant qu'observateur
    RegleConway conway;
    Simulation sim(std::move(relue), conway, 2);
    SauvegardeSimulation sauvegarde("test_unitaire", dossierTemp);
    sim.ajouterObservateur(sauvegarde);
    sim.avancer();

    VERIFIER(std::filesystem::exists(sauvegarde.dossierSortie() / "gen_0000.txt"));
    VERIFIER(std::filesystem::exists(sauvegarde.dossierSortie() / "gen_0001.txt"));

    // Nettoyage des fichiers temporaires
    std::filesystem::remove_all(dossierTemp);
}

// ============================================================================
// 5. TEST PARAMETRE (Grille attendue apres N iterations)
// ============================================================================
bool grillesIdentiques(const Grille& a, const Grille& b) {
    if (a.getLargeur() != b.getLargeur() || a.getHauteur() != b.getHauteur()) {
        return false;
    }
    for (int ligne = 0; ligne < a.getHauteur(); ++ligne) {
        for (int colonne = 0; colonne < a.getLargeur(); ++colonne) {
            const Cellule& ca = a.getCellule(ligne, colonne);
            const Cellule& cb = b.getCellule(ligne, colonne);
            if (ca.estVivante() != cb.estVivante() || ca.estObstacle() != cb.estObstacle()) {
                return false;
            }
        }
    }
    return true;
}

// Vérifie l'état de la grille après un nombre arbitraire d'itérations par rapport à une grille attendue.
void verifierEvolution(Grille grille, const Grille& grilleAttendue, int iterations, const RegleEvolution& regle) {
    for (int i = 0; i < iterations; ++i) {
        grille.evoluer(regle);
    }
    VERIFIER(grillesIdentiques(grille, grilleAttendue));
}

void testerEvolutionParametree() {
    RegleConway conway;

    // 1. Clignotant 3x3 (0, 1, 2 et 17 iterations)
    Grille grilleHorizontale(3, 3);
    grilleHorizontale.definirVie(1, 0, true);
    grilleHorizontale.definirVie(1, 1, true);
    grilleHorizontale.definirVie(1, 2, true);

    Grille grilleVerticale(3, 3);
    grilleVerticale.definirVie(0, 1, true);
    grilleVerticale.definirVie(1, 1, true);
    grilleVerticale.definirVie(2, 1, true);

    verifierEvolution(grilleHorizontale, grilleHorizontale, 0, conway);
    verifierEvolution(grilleHorizontale, grilleVerticale, 1, conway);
    verifierEvolution(grilleHorizontale, grilleHorizontale, 2, conway);
    verifierEvolution(grilleHorizontale, grilleVerticale, 17, conway);

    // 2. Bloc stable 4x4 apres 10 iterations
    Grille bloc(4, 4);
    bloc.definirVie(1, 1, true);
    bloc.definirVie(1, 2, true);
    bloc.definirVie(2, 1, true);
    bloc.definirVie(2, 2, true);
    verifierEvolution(bloc, bloc, 10, conway);

    // 3. Planeur sur grille 6x6 decale de (+1, +1) apres 4 iterations
    Grille planeurDepart(6, 6);
    planeurDepart.definirVie(0, 1, true);
    planeurDepart.definirVie(1, 2, true);
    planeurDepart.definirVie(2, 0, true);
    planeurDepart.definirVie(2, 1, true);
    planeurDepart.definirVie(2, 2, true);

    Grille planeurAttendu(6, 6);
    planeurAttendu.definirVie(1, 2, true);
    planeurAttendu.definirVie(2, 3, true);
    planeurAttendu.definirVie(3, 1, true);
    planeurAttendu.definirVie(3, 2, true);
    planeurAttendu.definirVie(3, 3, true);
    verifierEvolution(planeurDepart, planeurAttendu, 4, conway);
}

} // namespace

int main() {
    std::cout << "Lancement des tests unitaires...\n";

    testerBusiness();
    testerServices();
    testerUseCase();
    testerPersistance();
    testerEvolutionParametree();

    std::cout << "Resultat : " << testsReussis << " reussi(s), "
              << testsEchoues << " echoue(s).\n";

    return testsEchoues == 0 ? 0 : 1;
}