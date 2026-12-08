#include "Motif.h"
#include <algorithm>

using namespace std;


Motif::Motif(const string& n, const vector<pair<int, int>>& cel) : nom(n), cellules(cel), hauteur(0), largeur(0) {
    for (const pair<int, int>& p : cellules) {
        hauteur = max(hauteur, p.first + 1);
        largeur = max(largeur, p.second + 1);
    }
}


const string& Motif::getNom() const{
    return nom;
}


const vector<pair<int, int>>& Motif::getCellules() const{
    return cellules;
}


int Motif::getHauteur() const{
    return hauteur;
}


int Motif::getLargeur() const{
    return largeur;
}


const vector<Motif>& Motif::catalogue() {
    static const vector<Motif> motifs = {
        Motif("planeur", {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}),
        Motif("clignotant", {{0, 0}, {0, 1}, {0, 2}}),
        Motif("bloc", {{0, 0}, {0, 1}, {1, 0}, {1, 1}}),
        Motif("vaisseau", {{0, 1}, {0, 4}, {1, 0}, {2, 0}, {2, 4}, {3, 0}, {3, 1}, {3, 2}, {3, 3}}),
        Motif("canon", {{4, 0}, {4, 1}, {5, 0}, {5, 1}, {4, 10}, {5, 10}, {6, 10}, {3, 11}, {7, 11}, {2, 12}, {8, 12},
                        {2, 13}, {8, 13}, {5, 14}, {3, 15}, {7, 15}, {4, 16}, {5, 16}, {6, 16}, {5, 17}, {2, 20},
                        {3, 20}, {4, 20}, {2, 21}, {3, 21}, {4, 21}, {1, 22}, {5, 22}, {0, 24}, {1, 24}, {5, 24},
                        {6, 24}, {2, 34}, {3, 34}, {2, 35}, {3, 35}}),
        Motif("R-pentomino", {{0, 1}, {0, 2}, {1, 0}, {1, 1}, {2, 1}}),
        Motif("gland", {{0, 1}, {1, 3}, {2, 0}, {2, 1}, {2, 4}, {2, 5}, {2, 6}})};
    return motifs;
}
