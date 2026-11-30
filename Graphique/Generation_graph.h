#pragma once

#include <string>

class Simulation;
class VueGrille;

namespace sf {
    class Clock;
    class Event;
    class RenderWindow;
}

class Graphique {
public:
    void lancer(Simulation& simulation);

private:
    static void adapterVue(sf::RenderWindow& fenetre);
    void traiterEvenement(sf::RenderWindow& fenetre, const sf::Event& evenement,
                         Simulation& simulation, VueGrille& vue, sf::Clock& horloge);
    bool traiterTouche(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                       Simulation& simulation, const VueGrille& vue, sf::Clock& horloge);
    bool traiterClic(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                     Simulation& simulation, const VueGrille& vue);
    std::wstring titre(const Simulation& simulation) const;

    bool enPause = false;
    int delaiMs = 500;
    std::wstring message;
};
