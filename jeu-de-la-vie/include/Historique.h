#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <fstream>
#include <string>
#include <vector>
#include "Generation.h"
#include "Grille.h"

class Historique
{
private :

    std::ofstream fichier;

public :

    Historique(const std::string& chemin, bool continuer);

    static std::string cheminPour(const std::string& fichierEntree);
    static std::vector<Generation> lire(const std::string& chemin);
    static void reecrire(const std::string& chemin, const std::vector<Generation>& generations, size_t jusqua);

    void enregistrer(const Grille& g, int iteration);
    void fermer();
};

#endif
