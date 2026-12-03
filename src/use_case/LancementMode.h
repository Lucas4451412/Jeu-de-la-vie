#pragma once

#include <string>

class Affichage;

// Prépare les objets du jeu et lance les modes demandés.
class LancerJeu {
public:
    // Gère les erreurs de lancement et renvoie le code de sortie de l'application.
    int executer(int argc, char* argv[]);

    // Cette constante de classe sert aux deux modes si aucune limite n'est fournie.
    static constexpr int limiteParDefaut = 500;
    void lancerAvecAffichage(Affichage& affichage, const std::string& nomFichier, int limite = limiteParDefaut);

private:
    // Regroupe les valeurs par défaut avant la lecture des arguments.
    struct Options {
        std::string mode = "tous";
        std::string fichier = "grilles/grille.txt";
        int limite = limiteParDefaut;
        bool aide = false;
    };

    static Options lireOptions(int argc, char* argv[]);
    static int lireLimiteIterations(const std::string& texte);
    static void afficherAide();
};
