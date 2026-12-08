#ifndef GESTIONNAIRESAUVEGARDE_H
#define GESTIONNAIRESAUVEGARDE_H

#include <string>
#include "Grille.h"

class GestionnaireSauvegarde
{
private :

    std::string chemin;

public :

    GestionnaireSauvegarde(const std::string& ch);

    static std::string cheminPour(const std::string& fichierEntree);

    bool existe() const;
    void sauvegarder(const Grille& g, int iteration) const;
    Grille charger(int& iteration) const;
};

#endif
