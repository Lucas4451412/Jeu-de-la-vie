#pragma once

#include <cstddef>
#include <string>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Vector2.hpp>

class Simulation;

namespace sf {
    class RenderTarget;
    class String;
}

class PanneauCommandes {
public:
    PanneauCommandes();

    bool estDisponible() const;
    void dessiner(sf::RenderTarget& cible, const Simulation& simulation, std::size_t cellulesVivantes,
                  int delaiMs, bool enPause, const std::wstring& message) const;

private:
    void dessinerTexte(sf::RenderTarget& cible, const sf::String& contenu, sf::Vector2f position,
                      unsigned int taille, sf::Color couleur, bool gras = false) const;
    void dessinerRaccourci(sf::RenderTarget& cible, const wchar_t* touche, const wchar_t* libelle,
                           sf::Vector2f position, bool actif = true) const;
    void dessinerLegende(sf::RenderTarget& cible, const wchar_t* libelle,
                        sf::Vector2f position, sf::Color couleur) const;

    sf::Font police;
    bool disponible;
};
