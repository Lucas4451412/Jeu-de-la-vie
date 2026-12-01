#include "Generation_graph.h"

#include <algorithm>

#include <SFML/Graphics.hpp>

#include "Disposition_graphique.h"
#include "Panneau_commandes.h"
#include "Simulation.h"
#include "Vue_grille.h"

void Graphique::lancer(Simulation& simulation) {
    enPause = false;
    delaiMs = 500;
    message.clear();

    const sf::VideoMode bureau = sf::VideoMode::getDesktopMode();
    const float facteur = std::min({1.f, bureau.width * 0.9f / Disposition::largeur,
                                    bureau.height * 0.85f / Disposition::hauteur});
    sf::RenderWindow fenetre(
        sf::VideoMode(static_cast<unsigned int>(Disposition::largeur * facteur),
                      static_cast<unsigned int>(Disposition::hauteur * facteur)),
        titre(simulation)
    );
    fenetre.setFramerateLimit(60);
    fenetre.setKeyRepeatEnabled(false);
    adapterVue(fenetre);

    const PanneauCommandes panneau;
    const sf::FloatRect surface = panneau.estDisponible()
        ? Disposition::carteGrille
        : sf::FloatRect(24.f, 24.f, Disposition::largeur - 48.f, Disposition::hauteur - 48.f);
    VueGrille vue(simulation.grille(), surface);
    sf::Clock horloge;
    std::wstring titreCourant = titre(simulation);

    while (fenetre.isOpen()) {
        sf::Event evenement;
        while (fenetre.isOpen() && fenetre.pollEvent(evenement)) {
            traiterEvenement(fenetre, evenement, simulation, vue, horloge);
        }
        if (!fenetre.isOpen()) {
            break;
        }

        if (!enPause && simulation.etat() == Simulation::Etat::EnCours &&
            horloge.getElapsedTime() >= sf::milliseconds(delaiMs)) {
            simulation.avancer();
            vue.actualiser(simulation.grille());
            horloge.restart();
        }

        const std::wstring nouveauTitre = titre(simulation);
        if (nouveauTitre != titreCourant) {
            fenetre.setTitle(nouveauTitre);
            titreCourant = nouveauTitre;
        }

        fenetre.clear(Disposition::fond);
        const sf::Vector2f pointeur = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));
        vue.dessiner(fenetre, pointeur);
        panneau.dessiner(fenetre, simulation, vue.nombreVivantes(), delaiMs, enPause, message);
        fenetre.display();
    }
}

void Graphique::adapterVue(sf::RenderWindow& fenetre) {
    const sf::Vector2u taille = fenetre.getSize();
    if (taille.x == 0 || taille.y == 0) {
        return;
    }

    const float ratioFenetre = static_cast<float>(taille.x) / taille.y;
    const float ratioContenu = Disposition::largeur / Disposition::hauteur;
    sf::FloatRect viewport(0.f, 0.f, 1.f, 1.f);
    // Centre la vue avec une marge si la fenêtre est redimensionnée.
    if (ratioFenetre > ratioContenu) {
        viewport.width = ratioContenu / ratioFenetre;
        viewport.left = (1.f - viewport.width) / 2.f;
    } else {
        viewport.height = ratioFenetre / ratioContenu;
        viewport.top = (1.f - viewport.height) / 2.f;
    }
    sf::View vue(sf::FloatRect(0.f, 0.f, Disposition::largeur, Disposition::hauteur));
    vue.setViewport(viewport);
    fenetre.setView(vue);
}

void Graphique::traiterEvenement(sf::RenderWindow& fenetre, const sf::Event& evenement,
                                 Simulation& simulation, VueGrille& vue, sf::Clock& horloge) {
    if (evenement.type == sf::Event::Closed) {
        fenetre.close();
        return;
    }
    if (evenement.type == sf::Event::Resized) {
        adapterVue(fenetre);
        return;
    }

    bool grilleModifiee = false;
    if (evenement.type == sf::Event::KeyPressed) {
        grilleModifiee = traiterTouche(fenetre, evenement, simulation, vue, horloge);
    } else if (evenement.type == sf::Event::MouseButtonPressed) {
        grilleModifiee = traiterClic(fenetre, evenement, simulation, vue);
    }
    if (grilleModifiee) {
        vue.actualiser(simulation.grille());
        horloge.restart();
    }
}

bool Graphique::traiterTouche(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                              Simulation& simulation, const VueGrille& vue, sf::Clock& horloge) {
    message.clear();
    const bool enCours = simulation.etat() == Simulation::Etat::EnCours;
    Simulation::Motif motif;

    switch (evenement.key.code) {
        case sf::Keyboard::Up:
            if (enCours) {
                delaiMs = std::max(50, delaiMs - 50);
            }
            return false;
        case sf::Keyboard::Down:
            if (enCours) {
                delaiMs = std::min(2000, delaiMs + 50);
            }
            return false;
        case sf::Keyboard::Space:
            if (enCours) {
                enPause = !enPause;
                horloge.restart();
            }
            return false;
        case sf::Keyboard::N:
            if (enCours && enPause) {
                simulation.avancer();
                return true;
            }
            return false;
        case sf::Keyboard::R:
            simulation.redemarrer();
            enPause = false;
            return true;
        case sf::Keyboard::T:
            simulation.basculerModeTorique();
            return true;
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

    const auto cellule = vue.celluleAuPoint(fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre)));
    if (!cellule) {
        message = L"Place le pointeur sur la grille pour insérer un motif.";
        return false;
    }
    if (!simulation.placerMotif(motif, cellule->y, cellule->x)) {
        message = L"Le motif déborde ou recouvre un obstacle.";
        return false;
    }
    return true;
}

bool Graphique::traiterClic(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                            Simulation& simulation, const VueGrille& vue) {
    const sf::Event::MouseButtonEvent& clic = evenement.mouseButton;
    const sf::Vector2f position = fenetre.mapPixelToCoords({clic.x, clic.y});
    const auto cellule = vue.celluleAuPoint(position);
    if (!cellule) {
        return false;
    }

    message.clear();
    // Dans sf::Vector2i, x désigne la colonne et y la ligne.
    if (clic.button == sf::Mouse::Right) {
        return simulation.basculerObstacle(cellule->y, cellule->x);
    }
    if (clic.button == sf::Mouse::Left) {
        if (simulation.basculerCellule(cellule->y, cellule->x)) {
            return true;
        }
        message = L"Cette cellule est figée. Libère-la avec le clic droit.";
    }
    return false;
}

std::wstring Graphique::titre(const Simulation& simulation) const {
    if (simulation.etat() != Simulation::Etat::EnCours) {
        return L"Jeu de la vie - Simulation terminée";
    }
    if (enPause) {
        return L"Jeu de la vie - En pause";
    }
    return L"Jeu de la vie - " + std::to_wstring(delaiMs) + L" ms";
}
