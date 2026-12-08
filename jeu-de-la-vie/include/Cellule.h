#ifndef CELLULE_H
#define CELLULE_H

#include <memory>
#include "EtatCellule.h"

class Regle;

class Cellule
{
private :

    std::unique_ptr<EtatCellule> etat;
    std::unique_ptr<EtatCellule> etatSuivant;

public :

    Cellule(std::unique_ptr<EtatCellule> e);
    Cellule(const Cellule& autre);
    Cellule(Cellule&& autre) = default;

    Cellule& operator=(const Cellule& autre);
    Cellule& operator=(Cellule&& autre) = default;

    bool estVivante() const;
    void setEtat(std::unique_ptr<EtatCellule> e);
    void preparerEvolution(int nb, const Regle& regle);
    bool appliquerEvolution();
};

#endif
