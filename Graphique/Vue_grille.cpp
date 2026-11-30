#include "Vue_grille.h"

#include <algorithm>

#include <SFML/Graphics/RenderTarget.hpp>

#include "Disposition_graphique.h"
#include "Grille.h"

VueGrille::VueGrille(const Grille& grille, const sf::FloatRect& emplacement)
    : largeur(grille.getlargeur()), hauteur(grille.gethauteur()),
      traits(sf::Lines), cellules(sf::Quads) {
    carte.setSize({emplacement.width, emplacement.height});
    carte.setPosition(emplacement.left, emplacement.top);
    carte.setFillColor(Disposition::carte);
    carte.setOutlineColor(Disposition::bordure);
    carte.setOutlineThickness(1.f);

    const float margeInterne = 18.f;
    tailleCase = std::min((emplacement.width - 2 * margeInterne) / largeur,
                         (emplacement.height - 2 * margeInterne) / hauteur);
    const float largeurPlateau = largeur * tailleCase;
    const float hauteurPlateau = hauteur * tailleCase;
    plateau = sf::FloatRect(emplacement.left + (emplacement.width - largeurPlateau) / 2.f,
                            emplacement.top + (emplacement.height - hauteurPlateau) / 2.f,
                            largeurPlateau, hauteurPlateau);
    fond.setSize({plateau.width, plateau.height});
    fond.setPosition(plateau.left, plateau.top);
    fond.setFillColor(Disposition::plateau);
    fond.setOutlineColor(Disposition::traitGrille);
    fond.setOutlineThickness(1.f);

    // Les lignes restent lisibles tant que les cases sont assez grandes.
    if (tailleCase >= 7.f) {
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

void VueGrille::actualiser(const Grille& grille) {
    cellules.clear();
    vivantes = 0;
    const float retrait = std::min(1.f, tailleCase / 8.f);
    for (int ligne = 0; ligne < hauteur; ++ligne) {
        for (int colonne = 0; colonne < largeur; ++colonne) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            const bool vivante = cellule.estVivante();
            vivantes += vivante;
            if (!vivante && !cellule.estObstacle()) {
                continue;
            }

            const sf::Color couleur = cellule.estObstacle()
                ? (vivante ? Disposition::obstacleVivant : Disposition::obstacleMort)
                : Disposition::vivante;
            const float gauche = plateau.left + colonne * tailleCase + retrait;
            const float haut = plateau.top + ligne * tailleCase + retrait;
            const float droite = gauche + tailleCase - 2.f * retrait;
            const float bas = haut + tailleCase - 2.f * retrait;
            cellules.append(sf::Vertex({gauche, haut}, couleur));
            cellules.append(sf::Vertex({droite, haut}, couleur));
            cellules.append(sf::Vertex({droite, bas}, couleur));
            cellules.append(sf::Vertex({gauche, bas}, couleur));
        }
    }
}

void VueGrille::dessiner(sf::RenderTarget& cible, sf::Vector2f pointeur) const {
    cible.draw(carte);
    cible.draw(fond);
    cible.draw(traits);
    cible.draw(cellules);

    if (const auto caseSurvolee = celluleAuPoint(pointeur)) {
        sf::RectangleShape cadre({tailleCase, tailleCase});
        cadre.setPosition(plateau.left + caseSurvolee->x * tailleCase,
                          plateau.top + caseSurvolee->y * tailleCase);
        cadre.setFillColor(sf::Color::Transparent);
        cadre.setOutlineColor(Disposition::texte);
        cadre.setOutlineThickness(-std::min(1.f, tailleCase / 8.f));
        cible.draw(cadre);
    }
}

std::optional<sf::Vector2i> VueGrille::celluleAuPoint(sf::Vector2f point) const {
    if (!plateau.contains(point)) {
        return std::nullopt;
    }
    const int colonne = static_cast<int>((point.x - plateau.left) / tailleCase);
    const int ligne = static_cast<int>((point.y - plateau.top) / tailleCase);
    return sf::Vector2i(std::min(colonne, largeur - 1), std::min(ligne, hauteur - 1));
}

std::size_t VueGrille::nombreVivantes() const {
    return vivantes;
}
