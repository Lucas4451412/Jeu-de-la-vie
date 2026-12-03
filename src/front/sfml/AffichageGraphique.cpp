#include "AffichageGraphique.h"

#include <algorithm>
#include <optional>

#include <SFML/Graphics.hpp>

#include "SauvegardeSimulation.h"
#include "DispositionGraphique.h"
#include "PanneauCommandes.h"
#include "Simulation.h"
#include "VueGrille.h"

AffichageGraphique::AffichageGraphique(bool sauvegarder) : sauvegarder(sauvegarder) {}

void AffichageGraphique::lancer(Simulation& simulation) {
    enPause = false;
    delaiMs = delaiInitialMs;
    message.clear();

    std::optional<SauvegardeSimulation> enregistreur;
    if (sauvegarder) {
        enregistreur.emplace("graphique");
        enregistreur->enregistrer(simulation); // Sauvegarde la génération 0.
    }

    // Utilise la résolution de l'écran. adapterVue centre ensuite le dessin.
    const sf::VideoMode modeEcran = sf::VideoMode::getDesktopMode();
    std::wstring titreCourant = titre(simulation);
    sf::RenderWindow fenetre(modeEcran, titreCourant, sf::Style::Fullscreen);
    // La cadence d’affichage et le délai entre générations sont indépendants.
    fenetre.setFramerateLimit(60);
    // Une pression déclenche une seule commande, même si la touche reste enfoncée.
    fenetre.setKeyRepeatEnabled(false);
    adapterVue(fenetre);

    // En cas d’échec du chargement de la police, la grille bénéficie de la place du panneau.
    const PanneauCommandes panneau;
    sf::FloatRect emplacementGrille = Disposition::carteGrille;
    if (!panneau.estDisponible()) {
        const float marge = 24;
        const float largeurDisponible = Disposition::largeur - 2 * marge;
        const float hauteurDisponible = Disposition::hauteur - 2 * marge;
        emplacementGrille = sf::FloatRect(marge, marge, largeurDisponible, hauteurDisponible);
    }
    VueGrille vue(simulation.grille(), emplacementGrille);
    sf::Clock horloge;

    while (fenetre.isOpen()) {
        // Traite les événements avant le calcul et le dessin, notamment la fermeture.
        sf::Event evenement;
        while (fenetre.isOpen() && fenetre.pollEvent(evenement)) {
            traiterEvenement(fenetre, evenement, simulation, vue, horloge);
        }
        if (!fenetre.isOpen()) {
            break;
        }

        // À l’échéance du délai, calcule un pas automatique puis actualise les cellules à dessiner.
        // Le délai suivant commence après cette mise à jour.
        const bool avanceAutomatique = !enPause && simulation.etat() == Simulation::Etat::EnCours;
        if (avanceAutomatique && horloge.getElapsedTime() >= sf::milliseconds(delaiMs)) {
            simulation.avancer();
            vue.actualiser(simulation.grille());
            if (enregistreur) {
                enregistreur->enregistrer(simulation);
            }
            horloge.restart();
        }

        const std::wstring nouveauTitre = titre(simulation);
        if (nouveauTitre != titreCourant) {
            fenetre.setTitle(nouveauTitre);
            titreCourant = nouveauTitre;
        }

        // La fenêtre continue de présenter la grille en pause et après la dernière génération.
        fenetre.clear(Disposition::fond);
        // La vue active convertit les pixels du pointeur dans le repère de dessin.
        // Le survol désigne ainsi la case affichée, y compris après un redimensionnement.
        const sf::Vector2i pointeurEnPixels = sf::Mouse::getPosition(fenetre);
        const sf::Vector2f pointeur = fenetre.mapPixelToCoords(pointeurEnPixels);
        vue.dessiner(fenetre, pointeur);
        panneau.dessiner(fenetre, simulation, vue.nombreVivantes(), delaiMs, enPause, message);
        fenetre.display();
    }
}

void AffichageGraphique::adapterVue(sf::RenderWindow& fenetre) {
    const sf::Vector2u tailleFenetre = fenetre.getSize();
    if (tailleFenetre.x == 0 || tailleFenetre.y == 0) {
        return;
    }

    // Compare les rapports largeur sur hauteur dans les deux repères.
    const float rapportFenetre = static_cast<float>(tailleFenetre.x) / tailleFenetre.y;
    const float rapportContenu = Disposition::largeur / Disposition::hauteur;
    // La zone de dessin utilise 1 pour la largeur ou la hauteur entière de la fenêtre.
    sf::FloatRect zoneDessin(0, 0, 1, 1);
    // Partage l’espace libre en deux marges pour afficher des cases carrées.
    if (rapportFenetre > rapportContenu) {
        zoneDessin.width = rapportContenu / rapportFenetre;
        zoneDessin.left = (1 - zoneDessin.width) / 2;
    } else {
        zoneDessin.height = rapportFenetre / rapportContenu;
        zoneDessin.top = (1 - zoneDessin.height) / 2;
    }
    // SFML projette le rectangle logique dans cette zone pour le dessin et la souris.
    const sf::FloatRect repereLogique(0, 0, Disposition::largeur, Disposition::hauteur);
    sf::View vueLogique(repereLogique);
    vueLogique.setViewport(zoneDessin);
    fenetre.setView(vueLogique);
}

void AffichageGraphique::traiterEvenement(sf::RenderWindow& fenetre, const sf::Event& evenement,
                                 Simulation& simulation, VueGrille& vue, sf::Clock& horloge) {
    bool vueAActualiser = false;
    switch (evenement.type) {
        case sf::Event::Closed:
            fenetre.close();
            return;
        case sf::Event::Resized:
            adapterVue(fenetre);
            return;
        case sf::Event::KeyPressed:
            // Échap peut fermer la fenêtre à tout moment, même après l'arrêt de la simulation.
            if (evenement.key.code == sf::Keyboard::Escape) {
                fenetre.close();
                return;
            }
            vueAActualiser = traiterTouche(fenetre, evenement, simulation, vue, horloge);
            break;
        case sf::Event::MouseButtonPressed:
            vueAActualiser = traiterClic(fenetre, evenement, simulation, vue);
            break;
        default:
            return;
    }
    // Les commandes qui demandent une actualisation repartent sur un délai complet
    // avant le prochain pas automatique.
    if (vueAActualiser) {
        vue.actualiser(simulation.grille());
        horloge.restart();
    }
}

bool AffichageGraphique::traiterTouche(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                              Simulation& simulation, const VueGrille& vue, sf::Clock& horloge) {
    message.clear();
    // Une simulation peut être EnCours pendant que l’interface est en pause.
    const bool simulationEnCours = simulation.etat() == Simulation::Etat::EnCours;
    const int delaiMinimalMs = 50;
    const int delaiMaximalMs = 2000;
    const int variationDelaiMs = 50;
    Simulation::Motif motif;

    switch (evenement.key.code) {
        // Les flèches ajustent le délai entre 50 et 2 000 ms par pas de 50 ms.
        case sf::Keyboard::Up:
            if (simulationEnCours) {
                delaiMs = std::max(delaiMinimalMs, delaiMs - variationDelaiMs);
            }
            return false;
        case sf::Keyboard::Down:
            if (simulationEnCours) {
                delaiMs = std::min(delaiMaximalMs, delaiMs + variationDelaiMs);
            }
            return false;
        // Après une reprise, le premier pas automatique attend un délai complet.
        case sf::Keyboard::Space:
            if (simulationEnCours) {
                enPause = !enPause;
                horloge.restart();
            }
            return false;
        // N exécute une génération si la simulation est en cours et mise en pause.
        case sf::Keyboard::N:
            if (simulationEnCours && enPause) {
                simulation.avancer();
                return true;
            }
            return false;
        // R restaure la grille initiale et retire la pause.
        case sf::Keyboard::R:
            simulation.redemarrer();
            enPause = false;
            return true;
        // En mode torique, le comptage des voisines se poursuit sur le bord opposé.
        case sf::Keyboard::T:
            simulation.basculerModeTorique();
            return true;
        // La rangée numérique et le pavé numérique sélectionnent les mêmes motifs.
        case sf::Keyboard::Num1:
        case sf::Keyboard::Numpad1:
            motif = Simulation::Motif::Planeur;
            break;
        case sf::Keyboard::Num2:
        case sf::Keyboard::Numpad2:
            motif = Simulation::Motif::Clignotant;
            break;
        case sf::Keyboard::Num3:
        case sf::Keyboard::Numpad3:
            motif = Simulation::Motif::Bloc;
            break;
        default:
            return false;
    }

    // Seules les touches de motif arrivent ici. La position actuelle choisit la case de départ.
    const sf::Vector2i pointeurEnPixels = sf::Mouse::getPosition(fenetre);
    const sf::Vector2f pointeur = fenetre.mapPixelToCoords(pointeurEnPixels);
    const std::optional<sf::Vector2i> caseVisee = vue.celluleAuPoint(pointeur);
    if (!caseVisee) {
        message = L"Place le pointeur sur la grille pour insérer un motif.";
        return false;
    }
    // Le modèle valide l’emprise du motif et les obstacles avant de l’appliquer.
    const int ligne = caseVisee->y;
    const int colonne = caseVisee->x;
    if (!simulation.placerMotif(motif, ligne, colonne)) {
        message = L"Le motif déborde ou recouvre un obstacle.";
        return false;
    }
    return true;
}

bool AffichageGraphique::traiterClic(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                            Simulation& simulation, const VueGrille& vue) {
    // La vue active convertit les pixels enregistrés lors du clic
    // avant de rechercher la case correspondante dans le plateau.
    const sf::Event::MouseButtonEvent& clic = evenement.mouseButton;
    const sf::Vector2i positionEnPixels(clic.x, clic.y);
    const sf::Vector2f position = fenetre.mapPixelToCoords(positionEnPixels);
    const std::optional<sf::Vector2i> caseVisee = vue.celluleAuPoint(position);
    if (!caseVisee) {
        return false;
    }

    message.clear();
    // Dans sf::Vector2i, x désigne la colonne et y la ligne.
    const int ligne = caseVisee->y;
    const int colonne = caseVisee->x;
    // Le clic droit fige ou libère la case. Le gauche bascule l’état d’une case libre.
    if (clic.button == sf::Mouse::Right) {
        return simulation.basculerObstacle(ligne, colonne);
    }
    if (clic.button == sf::Mouse::Left) {
        if (simulation.basculerCellule(ligne, colonne)) {
            return true;
        }
        message = L"Cette cellule est figée. Libère-la avec le clic droit.";
    }
    return false;
}

std::wstring AffichageGraphique::titre(const Simulation& simulation) const {
    // La fin de la simulation prime sur l’indicateur de pause.
    if (simulation.etat() != Simulation::Etat::EnCours) {
        return L"Jeu de la vie - Simulation terminée";
    }
    if (enPause) {
        return L"Jeu de la vie - En pause";
    }
    return L"Jeu de la vie - " + std::to_wstring(delaiMs) + L" ms";
}
