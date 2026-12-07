#ifndef AFFICHAGEGRAPHIQUE_H
#define AFFICHAGEGRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Affichage.h"

class AffichageGraphique : public Affichage
{
private :

    sf::RenderWindow fenetre;
    int tailleCellule;
    sf::Time delai;
    bool enPause;
    bool ferme;
    int iterationCourante;

    void ouvrir(unsigned int largeur, unsigned int hauteur);
    void mettreAJourTitre();
    void gererEvenements();
    void dessinerGrille(const Grille& g);

public :

    AffichageGraphique(int taille = 10, int delaiMs = 100);

    void afficher(const Grille& g, int iteration) override;
    bool estActif() const override;
    bool demanderReprise() override;
    void annoncerFin(RaisonFin raison, int iteration) override;
};

#endif
