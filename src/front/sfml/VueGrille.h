#pragma once

#include <cstddef>
#include <optional>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>

class Grille;

namespace sf {
    class RenderTarget;
}

// Prépare la géométrie SFML et relie un point de la vue à une case.
class VueGrille {
public:
    VueGrille(const Grille& grille, const sf::FloatRect& emplacement);

    // Reconstruit les carrés des cellules et le total après une lecture de la grille.
    void actualiser(const Grille& grille);
    // Réutilise les formes préparées. Le survol suit la souris à chaque image.
    void dessiner(sf::RenderTarget& cible, sf::Vector2f pointeur) const;
    // Une valeur vide signale un point hors plateau. Les indices suivent l’ordre colonne, ligne.
    std::optional<sf::Vector2i> celluleAuPoint(sf::Vector2f point) const;
    std::size_t nombreVivantes() const;

private:
    int largeur; // Nombre de colonnes.
    int hauteur; // Nombre de lignes.
    float tailleCase;
    sf::FloatRect plateau;
    sf::RectangleShape carte;
    sf::RectangleShape fond;
    // SFML peut dessiner tous les traits et tous les carrés en deux appels séparés.
    sf::VertexArray traits;
    sf::VertexArray cellules;
    std::size_t vivantes = 0;
};
