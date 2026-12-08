#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include "Affichage.h"
#include "GestionnaireSauvegarde.h"
#include "Grille.h"
#include "RaisonFin.h"

class Application
{
private :

    std::string chemin;
    std::string mode;
    int n;
    bool torique;
    GestionnaireSauvegarde sauvegarde;
    std::string cheminHistorique;

    void lancerConsole();
    void lancerGraphique();
    RaisonFin jouer(Affichage& aff, Grille g, int iterDepart, bool avecSauvegarde);

public :

    Application(const std::string& ch, const std::string& m, int nb, bool tor);

    void executer();
};

#endif
