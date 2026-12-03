#pragma once

#include <string>

#include "Affichage.h"

class Simulation;
class VueGrille;

namespace sf {
    class Clock;
    class Event;
    class RenderWindow;
}

// La boucle SFML relie les commandes de l’utilisateur à la simulation et au rendu.
class AffichageGraphique : public Affichage {
public:
    explicit AffichageGraphique(bool sauvegarder = true);
    void lancer(Simulation& simulation) override;

private:
    static void adapterVue(sf::RenderWindow& fenetre);
    void traiterEvenement(sf::RenderWindow& fenetre, const sf::Event& evenement,
                         Simulation& simulation, VueGrille& vue, sf::Clock& horloge);
    // Les deux méthodes renvoient true si la commande demande une actualisation de la grille.
    bool traiterTouche(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                       Simulation& simulation, const VueGrille& vue, sf::Clock& horloge);
    bool traiterClic(const sf::RenderWindow& fenetre, const sf::Event& evenement,
                     Simulation& simulation, const VueGrille& vue);
    std::wstring titre(const Simulation& simulation) const;

    // Ces réglages contrôlent le rythme des générations depuis l’interface.
    static constexpr int delaiInitialMs = 500;
    bool sauvegarder;
    bool enPause = false;
    int delaiMs = delaiInitialMs;
    std::wstring message;
};
