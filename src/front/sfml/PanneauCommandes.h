#pragma once

#include <cstddef>
#include <string>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Vector2.hpp>

class Grille;
class Simulation;

namespace sf {
    class RenderTarget;
    class String;
}

// Affiche la progression, l’état de la grille et les commandes disponibles.
class PanneauCommandes {
public:
    PanneauCommandes();

    // Le contrôleur consulte ce résultat pour choisir l’agencement de la fenêtre.
    bool estDisponible() const;
    void dessiner(sf::RenderTarget& cible, const Simulation& simulation, std::size_t cellulesVivantes,
                  int delaiMs, bool enPause, const std::wstring& message) const;

private:
    // Ces méthodes découpent l'affichage en zones faciles à retrouver dans le .cpp.
    void dessinerInformationsGrille(sf::RenderTarget& cible, const Grille& grille,
                                    std::size_t cellulesVivantes, const std::wstring& message) const;
    void dessinerProgression(sf::RenderTarget& cible, const Simulation& simulation,
                             int delaiMs, bool enPause) const;
    void dessinerCommandes(sf::RenderTarget& cible, bool enCours, bool enPause) const;

    // Les éléments ci-dessous servent à construire chacune de ces zones.
    void dessinerTexte(sf::RenderTarget& cible, const sf::String& contenu, sf::Vector2f position,
                      unsigned int taille, sf::Color couleur, bool gras = false) const;
    void dessinerRaccourci(sf::RenderTarget& cible, const sf::String& touche, const sf::String& libelle,
                           sf::Vector2f position, bool actif = true) const;
    void dessinerFleche(sf::RenderTarget& cible, sf::Vector2f centre, bool versLeHaut,
                       sf::Color couleur) const;
    void dessinerLegende(sf::RenderTarget& cible, const sf::String& libelle,
                        sf::Vector2f position, sf::Color couleur) const;

    // La police est conservée aussi longtemps que des textes peuvent être dessinés.
    sf::Font police;
    bool disponible;
};
