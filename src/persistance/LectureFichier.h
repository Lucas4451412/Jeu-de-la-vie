#pragma once

#include <string>
#include "Grille.h"

Grille lireGrille(const std::string& nomFichier);
void ecrireGrille(const std::string& nomFichier, const Grille& grille);