#include "Generation.h"


Generation::Generation(int num, const Grille& g)
    : numero(num), lignes(g.getLignes()), colonnes(g.getColonnes()), vivantes(g.getLignes() * g.getColonnes()) {
    for (int l = 0; l < lignes; l++) {
        for (int c = 0; c < colonnes; c++) {
            vivantes[l * colonnes + c] = g.getCellule(l, c).estVivante();
        }
    }
}


Generation::Generation(int num, int lg, int col, const std::vector<bool>& viv)
    : numero(num), lignes(lg), colonnes(col), vivantes(viv) {}


int Generation::getNumero() const{
    return numero;
}


Grille Generation::versGrille() const {
    Grille g(lignes, colonnes);
    for (int l = 0; l < lignes; l++) {
        for (int c = 0; c < colonnes; c++) {
            if (vivantes[l * colonnes + c]) {
                g.definirVivante(l, c, true);
            }
        }
    }
    return g;
}
