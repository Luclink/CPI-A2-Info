#ifndef TESTUNITAIRE_H
#define TESTUNITAIRE_H

#include <string>
#include <vector>
#include "Grille.h"

class TestUnitaire
{
private :

    static Grille creerGrille(const std::vector<std::string>& motif);
    static bool afficherResultat(const std::string& nom, bool ok);

public :

    static bool verifier(Grille initiale, const Grille& attendue, int nbIterations);
    static bool lancerTous();
};

#endif
