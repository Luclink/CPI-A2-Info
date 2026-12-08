#include "Grille.h"
#include "EtatMort.h"
#include "EtatVivant.h"
#include "Regle.h"
#include <stdexcept>

using namespace std;


Grille::Grille(int lg, int col, bool tor) : lignes(lg), colonnes(col), torique(tor) {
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


bool Grille::estTorique() const{
    return torique;
}


void Grille::setTorique(bool tor) {
    torique = tor;
}


const Cellule& Grille::getCellule(int l, int c) const {
    return cellules[index(l, c)];
}


void Grille::definirCellule(int l, int c, unique_ptr<EtatCellule> e) {
    cellules[index(l, c)].setEtat(std::move(e));
}


void Grille::definirVivante(int l, int c, bool vivante) {
    if (vivante) {
        definirCellule(l, c, make_unique<EtatVivant>());
    }
    else {
        definirCellule(l, c, make_unique<EtatMort>());
    }
}


void Grille::vider() {
    for (Cellule& cellule : cellules) {
        cellule.setEtat(make_unique<EtatMort>());
    }
}


int Grille::compterVivantes() const {
    int nb = 0;
    for (const Cellule& cellule : cellules) {
        if (cellule.estVivante()) {
            nb++;
        }
    }
    return nb;
}


Grille Grille::redimensionner(int lg, int col) const {
    Grille nouvelle(lg, col, torique);
    int decalageL = (lg - lignes) / 2;
    int decalageC = (col - colonnes) / 2;
    for (int l = 0; l < lignes; l++) {
        for (int c = 0; c < colonnes; c++) {
            int nl = l + decalageL;
            int nc = c + decalageC;
            bool dansNouvelle = (nl >= 0 && nl < lg && nc >= 0 && nc < col);
            if (dansNouvelle && getCellule(l, c).estVivante()) {
                nouvelle.definirVivante(nl, nc, true);
            }
        }
    }
    return nouvelle;
}


void Grille::placerMotif(const Motif& m, int l, int c) {
    int origineL = l - m.getHauteur() / 2;
    int origineC = c - m.getLargeur() / 2;
    for (const pair<int, int>& p : m.getCellules()) {
        int nl = origineL + p.first;
        int nc = origineC + p.second;
        if (torique) {
            nl = ((nl % lignes) + lignes) % lignes;
            nc = ((nc % colonnes) + colonnes) % colonnes;
        }
        if (nl >= 0 && nl < lignes && nc >= 0 && nc < colonnes) {
            definirVivante(nl, nc, true);
        }
    }
}


int Grille::compterVoisinesVivantes(int l, int c) const {
    int nb = 0;
    for (int dl = -1; dl <= 1; dl++) {
        for (int dc = -1; dc <= 1; dc++) {
            int vl = l + dl;
            int vc = c + dc;
            if (torique) {
                vl = (vl + lignes) % lignes;
                vc = (vc + colonnes) % colonnes;
            }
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
