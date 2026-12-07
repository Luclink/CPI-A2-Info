#include "GestionnaireFichier.h"
#include "EtatMort.h"
#include "EtatVivant.h"
#include <fstream>
#include <stdexcept>

using namespace std;


Grille GestionnaireFichier::charger(const string& chemin) {
    ifstream fichier(chemin);
    if (!fichier) {
        throw runtime_error("impossible d'ouvrir le fichier \"" + chemin + "\"");
    }
    return lire(fichier);
}


void GestionnaireFichier::sauvegarder(const Grille& g, const string& chemin) {
    ofstream fichier(chemin);
    if (!fichier) {
        throw runtime_error("impossible d'écrire le fichier \"" + chemin + "\"");
    }
    ecrire(g, fichier);
}


Grille GestionnaireFichier::lire(istream& flux) {
    int lg = 0;
    int col = 0;
    if (!(flux >> lg >> col) || lg <= 0 || col <= 0) {
        throw runtime_error("la première ligne doit contenir deux entiers positifs : lignes colonnes");
    }

    Grille g(lg, col);
    for (int l = 0; l < lg; l++) {
        for (int c = 0; c < col; c++) {
            int valeur;
            if (!(flux >> valeur)) {
                throw runtime_error("valeur manquante ou invalide à la ligne " + to_string(l + 1)
                                    + ", colonne " + to_string(c + 1) + " de la matrice");
            }
            if (valeur == 1) {
                g.definirCellule(l, c, make_unique<EtatVivant>());
            }
            else if (valeur == 0) {
                g.definirCellule(l, c, make_unique<EtatMort>());
            }
            else {
                throw runtime_error("valeur " + to_string(valeur) + " interdite (0 ou 1 attendu) à la ligne "
                                    + to_string(l + 1) + ", colonne " + to_string(c + 1));
            }
        }
    }
    return g;
}


void GestionnaireFichier::ecrire(const Grille& g, ostream& flux) {
    flux << g.getLignes() << " " << g.getColonnes() << "\n";
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            if (c > 0) {
                flux << " ";
            }
            flux << (g.getCellule(l, c).estVivante() ? 1 : 0);
        }
        flux << "\n";
    }
}
