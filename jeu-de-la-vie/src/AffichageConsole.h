#ifndef AFFICHAGECONSOLE_H
#define AFFICHAGECONSOLE_H

#include <string>
#include "Affichage.h"

class AffichageConsole : public Affichage
{
private :

    std::string dossierSortie;

    void viderDossier() const;

public :

    AffichageConsole(const std::string& fichierEntree);

    void afficher(const Grille& g, int iteration) override;
    bool estActif() const override;
    bool demanderReprise() override;
    void annoncerFin(RaisonFin raison, int iteration) override;
};

#endif
