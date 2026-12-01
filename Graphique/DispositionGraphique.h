#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>

// Constantes partagées par le contrôleur, la grille et le panneau.
namespace Disposition {

// La vue SFML projette ce repère logique dans la fenêtre réelle.
inline constexpr float largeur = 976;
inline constexpr float hauteur = 650;

// Chaque rectangle donne le coin supérieur gauche, puis la largeur et la hauteur.
inline const sf::FloatRect carteGrille(24, 110, 544, 468);
inline const sf::FloatRect carteCommandes(592, 24, 360, 602);

// Le fond couvre la fenêtre. Les cartes encadrent le plateau ou les commandes.
inline const sf::Color fond(70, 23, 40);
inline const sf::Color carte(48, 26, 36);
inline const sf::Color plateau(31, 16, 24);
inline const sf::Color bordure(115, 69, 88);
inline const sf::Color traitGrille(78, 47, 60);
inline const sf::Color touche(80, 43, 58);
inline const sf::Color texte(250, 236, 242);
inline const sf::Color secondaire(218, 183, 197);
// Ces trois teintes identifient aussi les cellules dans la légende.
inline const sf::Color vivante(232, 220, 202);
inline const sf::Color obstacleVivant(250, 191, 110);
inline const sf::Color obstacleMort(175, 154, 221);

} // namespace Disposition
