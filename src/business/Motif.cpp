#include "Motif.h"

#include <stdexcept>
#include <utility>

Motif::Motif(std::string nom, std::vector<std::string> lignes)
    : nom(std::move(nom)), lignes(std::move(lignes)) {
    if (this->lignes.empty() || this->lignes[0].empty()) {
        throw std::invalid_argument("Un motif ne peut pas être vide.");
    }
    largeur = static_cast<int>(this->lignes[0].size());
    for (const std::string& ligne : this->lignes) {
        if (static_cast<int>(ligne.size()) != largeur) {
            throw std::invalid_argument("Toutes les lignes d'un motif doivent avoir la même largeur.");
        }
    }
}

const std::string& Motif::getNom() const {
    return nom;
}

int Motif::getHauteur() const {
    return static_cast<int>(lignes.size());
}

int Motif::getLargeur() const {
    return largeur;
}

bool Motif::estVivante(int ligne, int colonne) const {
    return lignes[ligne][colonne] == '1';
}

Motif Motif::planeur() {
    return Motif("Planeur", {
        "010",
        "001",
        "111"
    });
}

Motif Motif::clignotant() {
    return Motif("Clignotant", {
        "111"
    });
}

Motif Motif::bloc() {
    return Motif("Bloc", {
        "11",
        "11"
    });
}