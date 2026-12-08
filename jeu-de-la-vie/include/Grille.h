#ifndef GRILLE_H
#define GRILLE_H

#include <memory>
#include <vector>
#include "Cellule.h"
#include "Motif.h"

class Regle;

class Grille
{
private :

    int lignes;
    int colonnes;
    std::vector<Cellule> cellules;
    bool torique;

    int index(int l, int c) const;

public :

    Grille(int lg, int col, bool tor = false);

    int getLignes() const;
    int getColonnes() const;
    bool estTorique() const;
    void setTorique(bool tor);
    const Cellule& getCellule(int l, int c) const;
    void definirCellule(int l, int c, std::unique_ptr<EtatCellule> e);
    void definirVivante(int l, int c, bool vivante);
    void vider();
    int compterVivantes() const;
    Grille redimensionner(int lg, int col) const;
    void placerMotif(const Motif& m, int l, int c);
    int compterVoisinesVivantes(int l, int c) const;
    bool evoluer(const Regle& regle);
    bool operator==(const Grille& autre) const;
};

#endif
