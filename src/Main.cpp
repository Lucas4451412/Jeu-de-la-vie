#include "FabriqueAffichageApp.h"
#include "LancementMode.h"

// argc compte les arguments. argv contient leur texte, avec le nom du programme en premier.
int main(int argc, char* argv[]) {
    FabriqueAffichageApp fabric;
    LancerJeu jeu;
    // Le lanceur choisit le mode et renvoie 0 en cas de succès, 1 en cas d'erreur.
    return jeu.executer(argc, argv, fabric);
}
