#pragma once

// Classe abstraite représentant un état possible d'une cellule.
class EtatCellule {
public:
    // Impose aux classes dérivées d'indiquer si l'état est vivant.
    virtual bool estVivante() const = 0;

    // Permet de détruire correctement un état via un pointeur EtatCellule.
    virtual ~EtatCellule() {}
};

// Représente une cellule de la grille et permet de gérer son état.
class Cellule {
private:
    friend class Grille;

    // Pointeur vers l'objet représentant l'état actuel de la cellule.
    EtatCellule* etat;
    bool obstacle = false;

    void definirVie(bool vivante);

public:
    Cellule();
    // Renvoie true si la cellule est vivante, sinon false.
    bool estVivante() const;

    // Change l'état de la cellule si elle est modifiable.
    void definirEtat(EtatCellule* nouvelEtat);

    bool estObstacle() const;

    // Fige l'état actuel ou rend la cellule à nouveau modifiable.
    void definirObstacle(bool obstacle);
};



// Représente l'état vivant d'une cellule.
class EtatVivante : public EtatCellule {
public:
    // Renvoie toujours true puisque cet objet représente l'état vivant.
    bool estVivante() const override;
};


class EtatMorte : public EtatCellule{
public:
    bool estVivante() const override;   

};
