#pragma once

#include <string>
#include <vector>

// Définit la méthode commune à toutes les règles d'évolution.
class RegleEvolution {
public:
    // La grille transmet l'état actuel de la cellule et le nombre de voisines vivantes.
    // Renvoie true si la cellule sera vivante à la prochaine génération.
    virtual bool determinerEtatSuivant(bool vivante, int voisinsVivants) const = 0;
    virtual std::string nom() const = 0;

    virtual ~RegleEvolution() = default;
};

// Représente la règle classique du Jeu de la vie.
class RegleConway : public RegleEvolution {
public:
    // Une cellule morte naît avec trois voisines. Une cellule vivante survit avec deux ou trois.
    bool determinerEtatSuivant(bool vivante, int voisinsVivants) const override;
    std::string nom() const override { return "Conway (B3/S23)"; }
};

class ReglePersonnalisee : public RegleEvolution {
public:
    ReglePersonnalisee(std::string nomRegle, std::vector<int> voisinsNaissance, std::vector<int> voisinsSurvie);
    
    bool determinerEtatSuivant(bool vivante, int voisinsVivants) const override;
    std::string nom() const override;

    // Quelques variantes.
    static ReglePersonnalisee conway();
    static ReglePersonnalisee highLife();
    static ReglePersonnalisee dayAndNight();

private:
    static bool contient(const std::vector<int>& liste, int valeur);

    std::string nomRegle;
    std::vector<int> naissance;
    std::vector<int> survie;
};