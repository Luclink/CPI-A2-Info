#include "Grille.h"
#include "EtatMort.h"
#include "Regle.h"
#include <stdexcept>

using namespace std;


Grille::Grille(int lg, int col) : lignes(lg), colonnes(col) {
    if (lg <= 0 || col <= 0) {
        throw invalid_argument("la taille de la grille doit être positive");
    }
    cellules.reserve(lg * col);
    for (int i = 0; i < lg * col; i++) {
        cellules.emplace_back(make_unique<EtatMort>());
    }
}


int Grille::index(int l, int c) const {
    if (l < 0 || l >= lignes || c < 0 || c >= colonnes) {
        throw out_of_range("case (" + to_string(l) + ", " + to_string(c) + ") hors de la grille");
    }
    return l * colonnes + c;
}


int Grille::getLignes() const{
    return lignes;
}


int Grille::getColonnes() const{
    return colonnes;
}


const Cellule& Grille::getCellule(int l, int c) const {
    return cellules[index(l, c)];
}


void Grille::definirCellule(int l, int c, unique_ptr<EtatCellule> e) {
    cellules[index(l, c)].setEtat(std::move(e));
}


int Grille::compterVoisinesVivantes(int l, int c) const {
    int nb = 0;
    for (int dl = -1; dl <= 1; dl++) {
        for (int dc = -1; dc <= 1; dc++) {
            int vl = l + dl;
            int vc = c + dc;
            bool estElleMeme = (dl == 0 && dc == 0);
            bool dansGrille = (vl >= 0 && vl < lignes && vc >= 0 && vc < colonnes);
            if (!estElleMeme && dansGrille && cellules[vl * colonnes + vc].estVivante()) {
                nb++;
            }
        }
    }
    return nb;
}


bool Grille::evoluer(const Regle& regle) {
    for (int l = 0; l < lignes; l++) {
        for (int c = 0; c < colonnes; c++) {
            cellules[l * colonnes + c].preparerEvolution(compterVoisinesVivantes(l, c), regle);
        }
    }

    bool aChange = false;
    for (Cellule& cellule : cellules) {
        if (cellule.appliquerEvolution()) {
            aChange = true;
        }
    }
    return aChange;
}


bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (size_t i = 0; i < cellules.size(); i++) {
        if (cellules[i].estVivante() != autre.cellules[i].estVivante()) {
            return false;
        }
    }
    return true;
}
