#include "RegleEvolution.h"

#include <algorithm>
#include <utility>

bool RegleConway::determinerEtatSuivant(bool vivante, int voisinsVivants) const {
    if (vivante) {
        // Une cellule vivante survit avec 2 ou 3 voisines vivantes.
        return (voisinsVivants == 2 || voisinsVivants == 3);
    }
    // Une cellule morte devient vivante avec exactement 3 voisines vivantes.
    return (voisinsVivants == 3);
}

ReglePersonnalisee::ReglePersonnalisee(std::string nomRegle, std::vector<int> voisinsNaissance, std::vector<int> voisinsSurvie)
    : nomRegle(std::move(nomRegle)), naissance(std::move(voisinsNaissance)), survie(std::move(voisinsSurvie)) {}

bool ReglePersonnalisee::determinerEtatSuivant(bool vivante, int voisinsVivants) const {
    if (vivante) {
        return contient(survie, voisinsVivants);
    }
    return contient(naissance, voisinsVivants);
}

std::string ReglePersonnalisee::nom() const {
    return nomRegle;
}

bool ReglePersonnalisee::contient(const std::vector<int>& liste, int valeur) {
    return std::find(liste.begin(), liste.end(), valeur) != liste.end();
}

ReglePersonnalisee ReglePersonnalisee::conway() {
    return ReglePersonnalisee("Conway (B3/S23)", {3}, {2, 3});
}

ReglePersonnalisee ReglePersonnalisee::highLife() {
    return ReglePersonnalisee("HighLife (B36/S23)", {3, 6}, {2, 3});
}

ReglePersonnalisee ReglePersonnalisee::dayAndNight() {
    return ReglePersonnalisee("Day & Night (B3678/S34678)", {3, 6, 7, 8}, {3, 4, 6, 7, 8});
}