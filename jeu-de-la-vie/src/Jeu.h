#ifndef JEU_H
#define JEU_H

#include <memory>
#include <string>
#include "Affichage.h"
#include "GestionnaireSauvegarde.h"
#include "Grille.h"
#include "Historique.h"
#include "RaisonFin.h"
#include "Regle.h"

class Jeu
{
private :

    Grille grille;
    std::unique_ptr<Regle> regle;
    Historique historique;
    int iteration;
    int iterationMax;
    bool stable;
    RaisonFin raisonFin;

public :

    Jeu(Grille g, std::unique_ptr<Regle> r, int iterMax, const std::string& cheminHistorique, int iterDepart = 0);

    void lancer(Affichage& aff, const GestionnaireSauvegarde& sauv);
    void iterer();
    bool estTermine() const;

    const Grille& getGrille() const;
    int getIteration() const;
    RaisonFin getRaisonFin() const;
};

#endif
