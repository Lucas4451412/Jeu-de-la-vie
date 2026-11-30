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

class VueGrille {
public:
    VueGrille(const Grille& grille, const sf::FloatRect& emplacement);

    void actualiser(const Grille& grille);
    void dessiner(sf::RenderTarget& cible, sf::Vector2f pointeur) const;
    std::optional<sf::Vector2i> celluleAuPoint(sf::Vector2f point) const;
    std::size_t nombreVivantes() const;

private:
    int largeur;
    int hauteur;
    float tailleCase;
    sf::FloatRect plateau;
    sf::RectangleShape carte;
    sf::RectangleShape fond;
    sf::VertexArray traits;
    sf::VertexArray cellules;
    std::size_t vivantes = 0;
};
