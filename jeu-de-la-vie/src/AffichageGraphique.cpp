#include "AffichageGraphique.h"
#include <iostream>

using namespace std;

const int DELAI_MIN_MS = 10;
const int DELAI_MAX_MS = 2000;
const int PAS_DELAI_MS = 20;


AffichageGraphique::AffichageGraphique(int taille, int delaiMs)
    : tailleCellule(taille), delai(sf::milliseconds(delaiMs)), enPause(false), ferme(false), iterationCourante(0) {}


void AffichageGraphique::ouvrir(unsigned int largeur, unsigned int hauteur) {
    if (!fenetre.isOpen() || fenetre.getSize() != sf::Vector2u(largeur, hauteur)) {
        fenetre.create(sf::VideoMode(largeur, hauteur), "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
    }
}


void AffichageGraphique::mettreAJourTitre() {
    string titre = "Jeu de la vie - iteration " + to_string(iterationCourante)
                   + " - delai " + to_string(delai.asMilliseconds()) + " ms";
    if (enPause) {
        titre += " - PAUSE";
    }
    fenetre.setTitle(titre);
}


void AffichageGraphique::gererEvenements() {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
            ferme = true;
        }
        else if (evenement.type == sf::Event::KeyPressed) {
            sf::Keyboard::Key touche = evenement.key.code;
            if (touche == sf::Keyboard::Escape) {
                fenetre.close();
                ferme = true;
            }
            else if (touche == sf::Keyboard::Space) {
                enPause = !enPause;
            }
            else if (touche == sf::Keyboard::Up || touche == sf::Keyboard::Add) {
                delai = sf::milliseconds(max(DELAI_MIN_MS, delai.asMilliseconds() - PAS_DELAI_MS));
            }
            else if (touche == sf::Keyboard::Down || touche == sf::Keyboard::Subtract) {
                delai = sf::milliseconds(min(DELAI_MAX_MS, delai.asMilliseconds() + PAS_DELAI_MS));
            }
            if (!ferme) {
                mettreAJourTitre();
            }
        }
    }
}


void AffichageGraphique::dessinerGrille(const Grille& g) {
    fenetre.clear(sf::Color::Black);
    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));
    cellule.setFillColor(sf::Color::White);
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            if (g.getCellule(l, c).estVivante()) {
                cellule.setPosition(c * tailleCellule, l * tailleCellule);
                fenetre.draw(cellule);
            }
        }
    }
    fenetre.display();
}


void AffichageGraphique::afficher(const Grille& g, int iteration) {
    if (ferme) {
        return;
    }
    iterationCourante = iteration;
    ouvrir(g.getColonnes() * tailleCellule, g.getLignes() * tailleCellule);
    mettreAJourTitre();
    dessinerGrille(g);

    sf::Clock horloge;
    while (!ferme && (enPause || horloge.getElapsedTime() < delai)) {
        gererEvenements();
        sf::sleep(sf::milliseconds(5));
    }
}


bool AffichageGraphique::estActif() const {
    return !ferme;
}


bool AffichageGraphique::demanderReprise() {
    const unsigned int largeur = 500;
    const unsigned int hauteur = 150;
    ouvrir(largeur, hauteur);
    fenetre.setTitle("Sauvegarde trouvee : C ou clic sur le vert = continuer, N ou clic sur le bleu = nouveau jeu");
    cout
        << "Une sauvegarde existe : dans la fenetre, appuyez sur C pour continuer ou N pour un nouveau jeu." << endl;

    sf::RectangleShape continuer(sf::Vector2f(largeur / 2.0f, hauteur));
    continuer.setFillColor(sf::Color(80, 170, 90));
    sf::RectangleShape nouveau(sf::Vector2f(largeur / 2.0f, hauteur));
    nouveau.setPosition(largeur / 2.0f, 0);
    nouveau.setFillColor(sf::Color(70, 110, 190));

    sf::Event evenement;
    while (fenetre.isOpen()) {
        fenetre.clear();
        fenetre.draw(continuer);
        fenetre.draw(nouveau);
        fenetre.display();

        if (!fenetre.waitEvent(evenement)) {
            break;
        }
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
            ferme = true;
        }
        else if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::C) {
                return true;
            }
            else if (evenement.key.code == sf::Keyboard::N) {
                return false;
            }
        }
        else if (evenement.type == sf::Event::MouseButtonPressed) {
            return evenement.mouseButton.x < static_cast<int>(largeur / 2);
        }
    }
    ferme = true;
    return false;
}


void AffichageGraphique::annoncerFin(RaisonFin raison, int iteration) {
    if (ferme) {
        return;
    }
    string message;
    if (raison == RaisonFin::STABLE) {
        message = "Arret automatique : la grille n'evolue plus (iteration " + to_string(iteration) + ")";
    }
    else {
        message = "Fin : nombre maximum d'iterations atteint (" + to_string(iteration) + ")";
    }
    fenetre.setTitle(message + " - fermez la fenetre");
    cout
        << message << endl;

    sf::Event evenement;
    while (fenetre.isOpen() && fenetre.waitEvent(evenement)) {
        if (evenement.type == sf::Event::Closed
            || (evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::Escape)) {
            fenetre.close();
        }
    }
    ferme = true;
}
