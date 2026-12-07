#ifndef GRILLE_H
#define GRILLE_H

#include <memory>
#include <vector>
#include "Cellule.h"

class Regle;

class Grille
{
private :

    int lignes;
    int colonnes;
    std::vector<Cellule> cellules;

    int index(int l, int c) const;

public :

    Grille(int lg, int col);

    int getLignes() const;
    int getColonnes() const;
    const Cellule& getCellule(int l, int c) const;
    void definirCellule(int l, int c, std::unique_ptr<EtatCellule> e);
    int compterVoisinesVivantes(int l, int c) const;
    bool evoluer(const Regle& regle);
    bool operator==(const Grille& autre) const;
};

#endif
