#pragma once

class Grille;

namespace sf {
    class RenderWindow;
}

class Graphique {
public:
    void lancer(const Grille& grille);

private:
    void renderGrid(sf::RenderWindow& window, const Grille& grille);
};