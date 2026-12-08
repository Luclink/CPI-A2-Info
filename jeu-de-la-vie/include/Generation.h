#ifndef GENERATION_H
#define GENERATION_H

#include <vector>
#include "Grille.h"

class Generation
{
private :

    int numero;
    int lignes;
    int colonnes;
    std::vector<bool> vivantes;

public :

    Generation(int num, const Grille& g);
    Generation(int num, int lg, int col, const std::vector<bool>& viv);

    int getNumero() const;
    Grille versGrille() const;
};

#endif
