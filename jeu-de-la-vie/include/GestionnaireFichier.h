#ifndef GESTIONNAIREFICHIER_H
#define GESTIONNAIREFICHIER_H

#include <istream>
#include <ostream>
#include <string>
#include "Grille.h"

class GestionnaireFichier
{
public :

    static Grille charger(const std::string& chemin);
    static void sauvegarder(const Grille& g, const std::string& chemin);

    static Grille lire(std::istream& flux);
    static void ecrire(const Grille& g, std::ostream& flux);
};

#endif
