#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <fstream>
#include <string>
#include "Grille.h"

class Historique
{
private :

    std::ofstream fichier;

public :

    Historique(const std::string& chemin, bool continuer);

    static std::string cheminPour(const std::string& fichierEntree);

    void enregistrer(const Grille& g, int iteration);
    void fermer();
};

#endif
