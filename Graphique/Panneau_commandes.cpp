#include "Panneau_commandes.h"

#include <algorithm>

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Vertex.hpp>

#include "Disposition_graphique.h"
#include "Simulation.h"

PanneauCommandes::PanneauCommandes()
    : disponible(police.loadFromFile("Graphique/ressources/tuffy.ttf")) {}

bool PanneauCommandes::estDisponible() const {
    return disponible;
}

void PanneauCommandes::dessiner(sf::RenderTarget& cible, const Simulation& simulation,
                               std::size_t cellulesVivantes, int delaiMs, bool enPause,
                               const std::wstring& message) const {
    if (!disponible) {
        return;
    }

    dessinerTexte(cible, L"Jeu de la vie", {24.f, 18.f}, 31, Disposition::texte, true);
    const Grille& grille = simulation.grille();
    const std::wstring dimensions = std::to_wstring(grille.gethauteur()) + L" × " +
        std::to_wstring(grille.getlargeur()) + L"  ·  " +
        std::to_wstring(cellulesVivantes) + L" cellules vivantes";
    dessinerTexte(cible, dimensions, {24.f, 61.f}, 17, Disposition::secondaire);
    if (!message.empty()) {
        dessinerTexte(cible, message, {24.f, 83.f}, 16, Disposition::obstacleVivant);
    }

    dessinerLegende(cible, L"Vivante", {24.f, 602.f}, Disposition::vivante);
    dessinerLegende(cible, L"Obstacle vivant", {132.f, 602.f}, Disposition::obstacleVivant);
    dessinerLegende(cible, L"Obstacle mort", {298.f, 602.f}, Disposition::obstacleMort);

    const sf::FloatRect& carte = Disposition::carteCommandes;
    const sf::Vector2f origine(carte.left, carte.top);
    sf::RectangleShape panneau({carte.width, carte.height});
    panneau.setPosition(origine);
    panneau.setFillColor(Disposition::carte);
    panneau.setOutlineColor(Disposition::bordure);
    panneau.setOutlineThickness(1.f);
    cible.draw(panneau);

    const bool enCours = simulation.etat() == Simulation::Etat::EnCours;
    std::wstring etat = enPause ? L"En pause" : L"En cours";
    if (simulation.etat() == Simulation::Etat::Stable) {
        etat = L"Terminée · grille stable";
    } else if (simulation.etat() == Simulation::Etat::LimiteAtteinte) {
        etat = L"Terminée · limite atteinte";
    }
    const sf::Color accent = enCours && enPause ? Disposition::obstacleVivant : Disposition::vivante;
    const std::wstring compteur = std::to_wstring(simulation.generation()) + L" / " +
                                  std::to_wstring(simulation.limite());
    dessinerTexte(cible, L"Génération", origine + sf::Vector2f(18.f, 13.f), 17, Disposition::secondaire);
    dessinerTexte(cible, compteur, origine + sf::Vector2f(18.f, 34.f), 33, Disposition::texte, true);
    dessinerTexte(cible, etat, origine + sf::Vector2f(18.f, 82.f), 19, accent, true);

    const float largeurBarre = carte.width - 36.f;
    sf::RectangleShape barre({largeurBarre, 5.f});
    barre.setPosition(origine + sf::Vector2f(18.f, 115.f));
    barre.setFillColor(Disposition::traitGrille);
    cible.draw(barre);
    const float avance = simulation.limite() == 0
        ? 1.f
        : static_cast<float>(simulation.generation()) / simulation.limite();
    barre.setSize({largeurBarre * avance, 5.f});
    barre.setFillColor(accent);
    cible.draw(barre);

    dessinerTexte(cible, std::to_wstring(delaiMs) + L" ms / génération",
                  origine + sf::Vector2f(18.f, 131.f), 16, Disposition::secondaire);
    dessinerTexte(cible, grille.estTorique() ? L"Grille torique" : L"Bords classiques",
                  origine + sf::Vector2f(207.f, 131.f), 16, Disposition::secondaire);

    sf::RectangleShape separateur({largeurBarre, 1.f});
    separateur.setPosition(origine + sf::Vector2f(18.f, 166.f));
    separateur.setFillColor(Disposition::bordure);
    cible.draw(separateur);
    dessinerTexte(cible, L"Commandes", origine + sf::Vector2f(18.f, 176.f), 19, Disposition::texte, true);

    dessinerRaccourci(cible, L"↑", L"Augmenter la vitesse", origine + sf::Vector2f(18.f, 208.f), enCours);
    dessinerRaccourci(cible, L"↓", L"Diminuer la vitesse", origine + sf::Vector2f(18.f, 241.f), enCours);
    dessinerRaccourci(cible, L"Espace", L"Pause / Reprendre", origine + sf::Vector2f(18.f, 274.f), enCours);
    dessinerRaccourci(cible, L"N", L"Avancer d’une génération en pause",
                      origine + sf::Vector2f(18.f, 307.f), enCours && enPause);
    dessinerRaccourci(cible, L"R", L"Redémarrer", origine + sf::Vector2f(18.f, 340.f));
    dessinerRaccourci(cible, L"T", L"Basculer le mode torique", origine + sf::Vector2f(18.f, 373.f));

    separateur.setPosition(origine + sf::Vector2f(18.f, 413.f));
    cible.draw(separateur);
    dessinerRaccourci(cible, L"Clic gauche", L"Basculer une cellule", origine + sf::Vector2f(18.f, 429.f));
    dessinerRaccourci(cible, L"Clic droit", L"Figer ou libérer une cellule", origine + sf::Vector2f(18.f, 462.f));

    dessinerTexte(cible, L"Motifs au pointeur", origine + sf::Vector2f(18.f, 505.f),
                  18, Disposition::texte, true);
    dessinerRaccourci(cible, L"1", L"Planeur", origine + sf::Vector2f(18.f, 540.f));
    dessinerRaccourci(cible, L"2", L"Clignotant", origine + sf::Vector2f(122.f, 540.f));
    dessinerRaccourci(cible, L"3", L"Bloc", origine + sf::Vector2f(257.f, 540.f));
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

void PanneauCommandes::dessinerRaccourci(sf::RenderTarget& cible, const wchar_t* touche,
                                      const wchar_t* libelle, sf::Vector2f position, bool actif) const {
    const sf::String symbole(touche);
    const float largeur = std::max(28.f, 12.f + 7.f * symbole.getSize());
    sf::RectangleShape forme({largeur, 25.f});
    forme.setPosition(position);
    forme.setFillColor(Disposition::touche);
    forme.setOutlineColor(Disposition::bordure);
    forme.setOutlineThickness(1.f);
    cible.draw(forme);

    const sf::Color couleur = actif ? Disposition::texte : Disposition::secondaire;
    const sf::Vector2f centre = position + sf::Vector2f(largeur / 2.f, 12.5f);
    if (symbole == L"↑" || symbole == L"↓") {
        const float sens = symbole == L"↑" ? -1.f : 1.f;
        const sf::Vector2f pointe = centre + sf::Vector2f(0.f, 6.f * sens);
        const sf::Vertex fleche[] = {
            {centre + sf::Vector2f(0.f, -6.f * sens), couleur}, {pointe, couleur},
            {centre + sf::Vector2f(-4.f, 2.f * sens), couleur}, {pointe, couleur},
            {centre + sf::Vector2f(4.f, 2.f * sens), couleur}, {pointe, couleur}
        };
        cible.draw(fleche, 6, sf::Lines);
    } else {
        sf::Text texte(symbole, police, 15);
        const sf::FloatRect formeTexte = texte.getLocalBounds();
        texte.setOrigin(formeTexte.left + formeTexte.width / 2.f,
                        formeTexte.top + formeTexte.height / 2.f);
        texte.setPosition(centre);
        texte.setFillColor(couleur);
        cible.draw(texte);
    }

    dessinerTexte(cible, libelle, position + sf::Vector2f(largeur + 12.f, 2.f), 17, couleur);
}

void PanneauCommandes::dessinerLegende(sf::RenderTarget& cible, const wchar_t* libelle,
                                     sf::Vector2f position, sf::Color couleur) const {
    sf::RectangleShape pastille({12.f, 12.f});
    pastille.setPosition(position + sf::Vector2f(0.f, 5.f));
    pastille.setFillColor(couleur);
    cible.draw(pastille);
    dessinerTexte(cible, libelle, position + sf::Vector2f(20.f, 0.f), 16, Disposition::secondaire);
}
