#include "PanneauCommandes.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Vertex.hpp>

#include "DispositionGraphique.h"
#include "Simulation.h"

namespace {
// Les positions et les tailles sont exprimées dans le repère logique du dessin SFML.
constexpr float margePanneau = 18;
constexpr float hauteurTouche = 25;
constexpr float espacementRaccourcis = 33;
}

// La police est chargée une fois pour chaque ouverture de fenêtre.
PanneauCommandes::PanneauCommandes()
    : disponible(police.loadFromFile("Graphique/ressources/tuffy.ttf")) {}

bool PanneauCommandes::estDisponible() const {
    return disponible;
}

void PanneauCommandes::dessiner(sf::RenderTarget& cible, const Simulation& simulation,
                               std::size_t cellulesVivantes, int delaiMs, bool enPause,
                               const std::wstring& message) const {
    // Le contrôleur prévoit une grille élargie lorsque la police est indisponible.
    if (!disponible) {
        return;
    }

    dessinerInformationsGrille(cible, simulation.grille(), cellulesVivantes, message);

    const sf::FloatRect& carte = Disposition::carteCommandes;
    sf::RectangleShape panneau({carte.width, carte.height});
    panneau.setPosition(carte.left, carte.top);
    panneau.setFillColor(Disposition::carte);
    panneau.setOutlineColor(Disposition::bordure);
    panneau.setOutlineThickness(1);
    cible.draw(panneau);

    // Le panneau lit l'état de la simulation pour indiquer les commandes disponibles.
    const bool enCours = simulation.etat() == Simulation::Etat::EnCours;
    dessinerProgression(cible, simulation, delaiMs, enPause);
    dessinerCommandes(cible, enCours, enPause);
}

void PanneauCommandes::dessinerInformationsGrille(sf::RenderTarget& cible, const Grille& grille,
                                                  std::size_t cellulesVivantes,
                                                  const std::wstring& message) const {
    const float gauche = Disposition::carteGrille.left;
    // Le titre, les dimensions et les retours d’action se trouvent au-dessus du plateau.
    dessinerTexte(cible, L"Jeu de la vie", {gauche, 18}, 31, Disposition::texte, true);
    // to_wstring convertit un nombre en texte large pour le réunir aux libellés L"...".
    const std::wstring dimensions = std::to_wstring(grille.getHauteur()) + L" × " +
        std::to_wstring(grille.getLargeur()) + L"  ·  " +
        std::to_wstring(cellulesVivantes) + L" cellules vivantes";
    dessinerTexte(cible, dimensions, {gauche, 61}, 17, Disposition::secondaire);
    if (!message.empty()) {
        dessinerTexte(cible, message, {gauche, 83}, 16, Disposition::obstacleVivant);
    }

    // La légende reprend les couleurs de VueGrille.
    const float ligneLegende = 602;
    dessinerLegende(cible, L"Vivante", {gauche, ligneLegende}, Disposition::vivante);
    dessinerLegende(cible, L"Obstacle vivant", {132, ligneLegende}, Disposition::obstacleVivant);
    dessinerLegende(cible, L"Obstacle mort", {298, ligneLegende}, Disposition::obstacleMort);
}

void PanneauCommandes::dessinerProgression(sf::RenderTarget& cible, const Simulation& simulation,
                                          int delaiMs, bool enPause) const {
    // Les lignes sont placées à partir du haut de la carte.
    const sf::FloatRect& carte = Disposition::carteCommandes;
    const float gauche = carte.left + margePanneau;
    const float haut = carte.top;
    const int generation = simulation.generation();
    const int limite = simulation.limite();
    const Simulation::Etat etatSimulation = simulation.etat();
    const bool pauseActive = etatSimulation == Simulation::Etat::EnCours && enPause;

    // Une pause active change à la fois le texte et la couleur de la progression.
    std::wstring etat = L"En cours";
    sf::Color accent = Disposition::vivante;
    if (pauseActive) {
        etat = L"En pause";
        accent = Disposition::obstacleVivant;
    } else if (etatSimulation == Simulation::Etat::Stable) {
        etat = L"Terminée - grille stable";
    } else if (etatSimulation == Simulation::Etat::LimiteAtteinte) {
        etat = L"Terminée - limite atteinte";
    }
    const std::wstring compteur = std::to_wstring(generation) + L" / " + std::to_wstring(limite);
    dessinerTexte(cible, L"Génération", {gauche, haut + 13}, 17, Disposition::secondaire);
    dessinerTexte(cible, compteur, {gauche, haut + 34}, 33, Disposition::texte, true);
    dessinerTexte(cible, etat, {gauche, haut + 82}, 19, accent, true);

    // Dessine la piste à largeur fixe avant de superposer la portion parcourue.
    const float largeurBarre = carte.width - 2 * margePanneau;
    const float hauteurBarre = 5;
    sf::RectangleShape barre({largeurBarre, hauteurBarre});
    barre.setPosition(gauche, haut + 115);
    barre.setFillColor(Disposition::traitGrille);
    cible.draw(barre);
    // Avec une limite de zéro, la simulation est terminée et la barre est pleine.
    float proportion = 1;
    if (limite > 0) {
        // La conversion en float permet d’obtenir une fraction, par exemple 2 / 5 = 0,4.
        proportion = static_cast<float>(generation) / limite;
    }
    barre.setSize({largeurBarre * proportion, hauteurBarre});
    barre.setFillColor(accent);
    cible.draw(barre);

    dessinerTexte(cible, std::to_wstring(delaiMs) + L" ms / génération",
                  {gauche, haut + 131}, 16, Disposition::secondaire);
    dessinerTexte(cible, simulation.grille().estTorique() ? L"Grille torique" : L"Bords classiques",
                  {carte.left + 207, haut + 131}, 16, Disposition::secondaire);
}

void PanneauCommandes::dessinerCommandes(sf::RenderTarget& cible, bool enCours, bool enPause) const {
    const sf::FloatRect& carte = Disposition::carteCommandes;
    const float gauche = carte.left + margePanneau;
    const float haut = carte.top;
    sf::RectangleShape separateur({carte.width - 2 * margePanneau, 1});
    separateur.setPosition(gauche, haut + 166);
    separateur.setFillColor(Disposition::bordure);
    cible.draw(separateur);
    dessinerTexte(cible, L"Commandes", {gauche, haut + 176}, 19, Disposition::texte, true);

    // Chaque raccourci clavier est dessiné une ligne plus bas que le précédent.
    float ligne = haut + 208;
    dessinerRaccourci(cible, L"↑", L"Augmenter la vitesse", {gauche, ligne}, enCours);
    ligne += espacementRaccourcis;
    dessinerRaccourci(cible, L"↓", L"Diminuer la vitesse", {gauche, ligne}, enCours);
    ligne += espacementRaccourcis;
    dessinerRaccourci(cible, L"Espace", L"Pause / Reprendre", {gauche, ligne}, enCours);
    ligne += espacementRaccourcis;
    // Le même test est utilisé par Graphique pour décider si N peut avancer la simulation.
    const bool pasAPasDisponible = enCours && enPause;
    dessinerRaccourci(cible, L"N", L"Avancer d’une génération en pause", {gauche, ligne}, pasAPasDisponible);
    ligne += espacementRaccourcis;
    dessinerRaccourci(cible, L"R", L"Redémarrer", {gauche, ligne});
    ligne += espacementRaccourcis;
    dessinerRaccourci(cible, L"T", L"Basculer le mode torique", {gauche, ligne});

    // Le second séparateur réserve une zone aux actions à la souris.
    separateur.setPosition(gauche, haut + 413);
    cible.draw(separateur);
    ligne = haut + 429;
    dessinerRaccourci(cible, L"Clic gauche", L"Basculer une cellule", {gauche, ligne});
    dessinerRaccourci(cible, L"Clic droit", L"Figer ou libérer une cellule", {gauche, ligne + espacementRaccourcis});

    // Les motifs sont regroupés sur une même ligne avec leurs touches de placement.
    dessinerTexte(cible, L"Motifs au pointeur", {gauche, haut + 505}, 18, Disposition::texte, true);
    const float ligneMotifs = haut + 540;
    dessinerRaccourci(cible, L"1", L"Planeur", {gauche, ligneMotifs});
    dessinerRaccourci(cible, L"2", L"Clignotant", {carte.left + 122, ligneMotifs});
    dessinerRaccourci(cible, L"3", L"Bloc", {carte.left + 257, ligneMotifs});

    dessinerRaccourci(cible, L"Échap", L"Fermer la fenêtre", {gauche, ligneMotifs + espacementRaccourcis});
}

void PanneauCommandes::dessinerTexte(sf::RenderTarget& cible, const sf::String& contenu,
                                    sf::Vector2f position, unsigned int taille,
                                    sf::Color couleur, bool gras) const {
    sf::Text texte(contenu, police, taille);
    texte.setPosition(position);
    texte.setFillColor(couleur);
    if (gras) {
        texte.setStyle(sf::Text::Bold);
    }
    cible.draw(texte);
}

void PanneauCommandes::dessinerRaccourci(sf::RenderTarget& cible, const sf::String& touche,
                                      const sf::String& libelle, sf::Vector2f position, bool actif) const {
    // Estime la largeur avec 7 unités par caractère et 12 unités pour les marges.
    float largeur = 12 + 7 * touche.getSize();
    const float largeurMinimale = 28;
    if (largeur < largeurMinimale) {
        largeur = largeurMinimale;
    }
    sf::RectangleShape forme({largeur, hauteurTouche});
    forme.setPosition(position);
    forme.setFillColor(Disposition::touche);
    forme.setOutlineColor(Disposition::bordure);
    forme.setOutlineThickness(1);
    cible.draw(forme);

    sf::Color couleur = Disposition::secondaire;
    if (actif) {
        couleur = Disposition::texte;
    }

    // Le centre d'un rectangle est à une demi-largeur et une demi-hauteur de son coin.
    const float centreX = position.x + largeur / 2;
    const float centreY = position.y + hauteurTouche / 2;
    const sf::Vector2f centre(centreX, centreY);
    const bool flecheHaut = touche == L"↑";
    if (flecheHaut || touche == L"↓") {
        dessinerFleche(cible, centre, flecheHaut, couleur);
    } else {
        sf::Text texte(touche, police, 15);
        // SFML mesure le rectangle réellement occupé par les lettres.
        const sf::FloatRect limitesTexte = texte.getLocalBounds();
        const float milieuX = limitesTexte.left + limitesTexte.width / 2;
        const float milieuY = limitesTexte.top + limitesTexte.height / 2;
        // L’origine du texte devient son milieu et vient se placer au centre de la touche.
        texte.setOrigin(milieuX, milieuY);
        texte.setPosition(centre);
        texte.setFillColor(couleur);
        cible.draw(texte);
    }

    const float espaceApresTouche = 12;
    dessinerTexte(cible, libelle, {position.x + largeur + espaceApresTouche, position.y + 2}, 17, couleur);
}

void PanneauCommandes::dessinerFleche(sf::RenderTarget& cible, sf::Vector2f centre, bool versLeHaut,
                                      sf::Color couleur) const {
    // Dans la vue SFML, y augmente vers le bas. Inverser le signe tourne la flèche vers le haut.
    float decalagePointe = 6;
    float decalageBranches = 2;
    if (versLeHaut) {
        decalagePointe = -decalagePointe;
        decalageBranches = -decalageBranches;
    }
    const sf::Vector2f pointe(centre.x, centre.y + decalagePointe);
    const sf::Vector2f pied(centre.x, centre.y - decalagePointe);
    const sf::Vector2f brancheGauche(centre.x - 4, centre.y + decalageBranches);
    const sf::Vector2f brancheDroite(centre.x + 4, centre.y + decalageBranches);
    // SFML trace un segment pour chaque paire de sommets.
    const sf::Vertex segments[] = {
        {pied, couleur}, {pointe, couleur},
        {brancheGauche, couleur}, {pointe, couleur},
        {brancheDroite, couleur}, {pointe, couleur}
    };
    cible.draw(segments, 6, sf::Lines);
}

void PanneauCommandes::dessinerLegende(sf::RenderTarget& cible, const sf::String& libelle,
                                     sf::Vector2f position, sf::Color couleur) const {
    const float taillePastille = 12;
    const float espaceApresPastille = 8;
    sf::RectangleShape pastille({taillePastille, taillePastille});
    pastille.setPosition(position.x, position.y + 5);
    pastille.setFillColor(couleur);
    cible.draw(pastille);

    const float debutTexte = position.x + taillePastille + espaceApresPastille;
    dessinerTexte(cible, libelle, {debutTexte, position.y}, 16, Disposition::secondaire);
}
