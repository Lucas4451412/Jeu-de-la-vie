#include <SFML/Graphics.hpp>
#include "Generation_graph.h"
#include "Grille.h"

// Chaque case occupe 10 pixels en largeur et en hauteur.
constexpr int cellSize = 10;

// La référence évite de copier la grille. const permet de la lire.
void Graphique::lancer(const Grille& grille) {
    // Convertit les dimensions de la grille en pixels.
    sf::RenderWindow window(
        sf::VideoMode(grille.getlargeur() * cellSize,
                      grille.gethauteur() * cellSize),
        "Jeu de la vie"
    );

    // Limite le rafraîchissement de la fenêtre à environ 60 images par seconde.
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        sf::Event event;

        // Traite les événements en attente, comme un clic sur la croix.
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                break; // Quitte la boucle des événements.
            }
        }

        // Dessine la grille si la fenêtre est encore ouverte.
        if (window.isOpen()) {
            renderGrid(window, grille);
        }
    }
}

void Graphique::renderGrid(sf::RenderWindow& window, const Grille& grille) {
    // Efface l'image précédente et remet le fond en noir.
    window.clear();

    // Dessine des carrés de 9 pixels pour laisser 1 pixel entre les cases.
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));

    for (int ligne = 0; ligne < grille.gethauteur(); ++ligne) {
        for (int colonne = 0; colonne < grille.getlargeur(); ++colonne) {
            if (grille.getCellule(ligne, colonne).estVivante()) {
                // x correspond à la colonne et y à la ligne.
                cell.setPosition(colonne * cellSize, ligne * cellSize);
                window.draw(cell);
            }
        }
    }

    // Affiche l'image une fois toutes les cellules dessinées.
    window.display();
}