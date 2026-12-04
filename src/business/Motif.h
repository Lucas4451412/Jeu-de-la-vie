#pragma once

#include <string>
#include <vector>

// Représente une forme prête à être posée sur la grille ('1' = vivante, '0' = inchangée).
class Motif {
public:
    Motif(std::string nom, std::vector<std::string> lignes);

    const std::string& getNom() const;
    int getHauteur() const;
    int getLargeur() const;
    bool estVivante(int ligne, int colonne) const;

    // Motifs prédéfinis.
    static Motif planeur();
    static Motif clignotant();
    static Motif bloc();

private:
    std::string nom;
    std::vector<std::string> lignes;
    int largeur = 0;
};