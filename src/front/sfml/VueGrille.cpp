#include "VueGrille.h"

#include <algorithm>

#include <SFML/Graphics/RenderTarget.hpp>

#include "DispositionGraphique.h"
#include "Grille.h"

namespace {
constexpr float retraitMaximal = 1;
}

VueGrille::VueGrille(const Grille& grille, const sf::FloatRect& emplacement)
    : largeur(grille.getLargeur()), hauteur(grille.getHauteur()),
      traits(sf::Lines), cellules(sf::Quads) {
    carte.setSize({emplacement.width, emplacement.height});
    carte.setPosition(emplacement.left, emplacement.top);
    carte.setFillColor(Disposition::carte);
    carte.setOutlineColor(Disposition::bordure);
    carte.setOutlineThickness(1);

    const float margeInterne = 18;
    const float largeurDisponible = emplacement.width - 2 * margeInterne;
    const float hauteurDisponible = emplacement.height - 2 * margeInterne;
    // Une case carrée doit tenir dans les deux dimensions. On retient la plus petite valeur.
    const float coteSelonLargeur = largeurDisponible / largeur;
    const float coteSelonHauteur = hauteurDisponible / hauteur;
    tailleCase = std::min(coteSelonLargeur, coteSelonHauteur);
    const float largeurPlateau = largeur * tailleCase;
    const float hauteurPlateau = hauteur * tailleCase;

    // Le centrage partage l'espace libre en deux marges égales sur chaque axe.
    const float gauchePlateau = emplacement.left + (emplacement.width - largeurPlateau) / 2;
    const float hautPlateau = emplacement.top + (emplacement.height - hauteurPlateau) / 2;
    plateau = sf::FloatRect(gauchePlateau, hautPlateau, largeurPlateau, hauteurPlateau);
    fond.setSize({plateau.width, plateau.height});
    fond.setPosition(plateau.left, plateau.top);
    fond.setFillColor(Disposition::plateau);
    fond.setOutlineColor(Disposition::traitGrille);
    fond.setOutlineThickness(1);

    // Sans assez de place, les traits masqueraient les cellules. Chaque trait a deux extrémités.
    const float tailleMinimaleAvecTraits = 7;
    if (tailleCase >= tailleMinimaleAvecTraits) {
        for (int colonne = 1; colonne < largeur; ++colonne) {
            const float x = plateau.left + colonne * tailleCase;
            traits.append(sf::Vertex({x, plateau.top}, Disposition::traitGrille));
            traits.append(sf::Vertex({x, plateau.top + plateau.height}, Disposition::traitGrille));
        }
        for (int ligne = 1; ligne < hauteur; ++ligne) {
            const float y = plateau.top + ligne * tailleCase;
            traits.append(sf::Vertex({plateau.left, y}, Disposition::traitGrille));
            traits.append(sf::Vertex({plateau.left + plateau.width, y}, Disposition::traitGrille));
        }
    }
    actualiser(grille);
}

// Reconstruit le lot de quadrilatères et son compteur depuis la grille courante.
void VueGrille::actualiser(const Grille& grille) {
    cellules.clear();
    vivantes = 0;
    // Le retrait diminue avec la taille des cases pour garder une surface colorée visible.
    const float retrait = std::min(retraitMaximal, tailleCase / 8);
    for (int ligne = 0; ligne < hauteur; ++ligne) {
        for (int colonne = 0; colonne < largeur; ++colonne) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            const bool vivante = cellule.estVivante();
            const bool obstacle = cellule.estObstacle();
            // Le compteur inclut les obstacles vivants. Une case morte libre laisse voir le plateau.
            if (vivante) {
                ++vivantes;
            }
            if (!vivante && !obstacle) {
                continue;
            }

            // La couleur combine la présence d’un obstacle et l’état vivant de la case.
            sf::Color couleur = Disposition::vivante;
            if (obstacle && vivante) {
                couleur = Disposition::obstacleVivant;
            } else if (obstacle) {
                couleur = Disposition::obstacleMort;
            }
            // La colonne fixe x et la ligne fixe y depuis le coin supérieur gauche du plateau.
            const float gauche = plateau.left + colonne * tailleCase + retrait;
            const float haut = plateau.top + ligne * tailleCase + retrait;
            const float droite = gauche + tailleCase - 2 * retrait;
            const float bas = haut + tailleCase - 2 * retrait;
            // Quatre sommets forment un quadrilatère dans le lot dessiné en un seul appel.
            cellules.append(sf::Vertex({gauche, haut}, couleur));
            cellules.append(sf::Vertex({droite, haut}, couleur));
            cellules.append(sf::Vertex({droite, bas}, couleur));
            cellules.append(sf::Vertex({gauche, bas}, couleur));
        }
    }
}

void VueGrille::dessiner(sf::RenderTarget& cible, sf::Vector2f pointeur) const {
    // Les fonds et le quadrillage précèdent les cellules, puis le cadre de survol se superpose.
    cible.draw(carte);
    cible.draw(fond);
    cible.draw(traits);
    cible.draw(cellules);

    const std::optional<sf::Vector2i> caseSurvolee = celluleAuPoint(pointeur);
    if (!caseSurvolee) {
        return;
    }
    // L'indice est multiplié par le côté de la case pour retrouver sa position.
    const float gaucheCase = plateau.left + caseSurvolee->x * tailleCase;
    const float hautCase = plateau.top + caseSurvolee->y * tailleCase;
    sf::RectangleShape cadre({tailleCase, tailleCase});
    cadre.setPosition(gaucheCase, hautCase);
    cadre.setFillColor(sf::Color::Transparent);
    cadre.setOutlineColor(Disposition::texte);
    // Une épaisseur négative trace la bordure à l’intérieur de la case.
    cadre.setOutlineThickness(-std::min(retraitMaximal, tailleCase / 8));
    cible.draw(cadre);
}

std::optional<sf::Vector2i> VueGrille::celluleAuPoint(sf::Vector2f point) const {
    // Les marges de la carte restent hors de la zone de sélection.
    if (!plateau.contains(point)) {
        return std::nullopt;
    }
    // Mesure la distance du pointeur depuis le coin du plateau, puis l'exprime en cases.
    const float distanceX = point.x - plateau.left;
    const float distanceY = point.y - plateau.top;
    // La conversion en int garde la partie entière. Par exemple, 2,7 donne l'indice 2.
    const int colonne = static_cast<int>(distanceX / tailleCase);
    const int ligne = static_cast<int>(distanceY / tailleCase);
    // Borne les indices au dernier rang pour absorber les arrondis près du bord.
    return sf::Vector2i(std::min(colonne, largeur - 1), std::min(ligne, hauteur - 1));
}

std::size_t VueGrille::nombreVivantes() const {
    return vivantes;
}
