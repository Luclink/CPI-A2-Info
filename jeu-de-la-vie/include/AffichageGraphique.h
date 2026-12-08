#ifndef AFFICHAGEGRAPHIQUE_H
#define AFFICHAGEGRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Affichage.h"
#include "ChoixMenu.h"
#include "Historique.h"

class AffichageGraphique : public Affichage
{
private :

    sf::RenderWindow fenetre;
    sf::Font police;
    bool pleinEcran;
    int vitesse;
    bool glisseCurseur;
    bool enPause;
    bool ferme;
    bool retourMenu;
    int iterationCourante;
    const Grille* grilleCourante;
    float tailleCellule;
    float hauteurBas;
    sf::Vector2f origine;
    std::vector<PlacementMotif> motifsEnAttente;

    void ouvrirFenetre();
    void basculerPleinEcran();
    void calculerDisposition(const Grille& g);
    sf::Time delai() const;
    float largeur() const;
    float hauteur() const;
    sf::FloatRect zoneCurseur() const;
    sf::FloatRect zoneFrise() const;
    sf::FloatRect zoneReprendre() const;
    size_t positionSurFrise(float x, size_t nombre) const;
    void dessinerFrise(size_t position, size_t nombre);
    void reglerVitesse(float x);

    bool traiterEvenementCommun(const sf::Event& e, bool avecCurseur);
    bool celluleSous(int x, int y, const Grille& g, int& l, int& c) const;
    void celluleVisee(const Grille& g, int& l, int& c) const;
    int toucheVersMotif(sf::Keyboard::Key touche) const;
    std::string aideMotifs() const;

    void dessinerTexte(const std::string& texte, float x, float y, unsigned int taille, sf::Color couleur);
    void dessinerTexteCentre(const std::string& texte, float y, unsigned int taille, sf::Color couleur);
    void dessinerGrille(const Grille& g);
    void dessinerBarre(const std::string& info, const std::string& aide, bool avecCurseur);
    void dessinerPartie();
    bool dessinerBouton(const std::string& texte, float y, bool actif, sf::Vector2i souris);
    bool dessinerBouton(const std::string& texte, sf::FloatRect zone, bool actif, sf::Vector2i souris, unsigned int taillePolice);

public :

    AffichageGraphique(int generationsParSeconde = 10);

    void afficher(const Grille& g, int iteration) override;
    bool estActif() const override;
    void annoncerFin(RaisonFin raison, int iteration) override;
    std::vector<PlacementMotif> recupererMotifs() override;

    bool estFermee() const;
    void afficherMessage(const std::string& message);
    ChoixMenu afficherMenu(const std::string& nomFichier, bool continuerPossible, bool historiquePossible);
    bool choisirTaille(int& lignes, int& colonnes, bool& torique, int lignesFichier, int colonnesFichier);
    bool editerGrille(Grille& g);
    int afficherHistorique(const std::vector<Generation>& generations);
};

#endif
