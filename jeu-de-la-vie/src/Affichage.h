#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "Grille.h"
#include "RaisonFin.h"

class Affichage
{
public :

    virtual ~Affichage() = default;

    virtual void afficher(const Grille& g, int iteration) = 0;
    virtual bool estActif() const = 0;
    virtual bool demanderReprise() = 0;
    virtual void annoncerFin(RaisonFin raison, int iteration) = 0;
};

#endif
