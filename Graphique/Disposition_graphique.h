#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>

namespace Disposition {

inline constexpr float largeur = 976.f;
inline constexpr float hauteur = 650.f;
inline const sf::FloatRect carteGrille(24.f, 110.f, 544.f, 468.f);
inline const sf::FloatRect carteCommandes(592.f, 24.f, 360.f, 602.f);

inline const sf::Color fond(70, 23, 40);
inline const sf::Color carte(48, 26, 36);
inline const sf::Color plateau(31, 16, 24);
inline const sf::Color bordure(115, 69, 88);
inline const sf::Color traitGrille(78, 47, 60);
inline const sf::Color touche(80, 43, 58);
inline const sf::Color texte(250, 236, 242);
inline const sf::Color secondaire(218, 183, 197);
inline const sf::Color vivante(232, 220, 202);
inline const sf::Color obstacleVivant(250, 191, 110);
inline const sf::Color obstacleMort(175, 154, 221);

} // namespace Disposition
