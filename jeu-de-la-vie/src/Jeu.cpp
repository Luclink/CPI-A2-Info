#include "Jeu.h"
#include <stdexcept>

using namespace std;


Jeu::Jeu(Grille g, unique_ptr<Regle> r, int iterMax, const string& cheminHistorique, int iterDepart)
    : grille(std::move(g)), regle(std::move(r)), historique(cheminHistorique, iterDepart > 0),
      iteration(iterDepart), iterationMax(iterMax), stable(false), raisonFin(RaisonFin::ITERATION_MAX) {
    if (!regle) {
        throw invalid_argument("le jeu a besoin d'une règle");
    }
    if (iterMax <= 0) {
        throw invalid_argument("le nombre d'itérations doit être positif");
    }
    if (iteration == 0) {
        historique.enregistrer(grille, iteration);
    }
}


void Jeu::lancer(Affichage& aff, const GestionnaireSauvegarde& sauv) {
    aff.afficher(grille, iteration);

    while (!estTermine() && aff.estActif()) {
        iterer();
        aff.afficher(grille, iteration);
    }

    if (stable) {
        raisonFin = RaisonFin::STABLE;
    }
    else if (iteration >= iterationMax) {
        raisonFin = RaisonFin::ITERATION_MAX;
    }
    else {
        raisonFin = RaisonFin::FERMETURE;
    }

    if (raisonFin == RaisonFin::FERMETURE) {
        sauv.sauvegarder(grille, iteration);
    }
    else {
        aff.annoncerFin(raisonFin, iteration);
        sauv.supprimer();
    }
    historique.fermer();
}


void Jeu::iterer() {
    bool aChange = grille.evoluer(*regle);
    iteration++;
    stable = !aChange;
    historique.enregistrer(grille, iteration);
}


bool Jeu::estTermine() const {
    return stable || iteration >= iterationMax;
}


const Grille& Jeu::getGrille() const{
    return grille;
}


int Jeu::getIteration() const{
    return iteration;
}


RaisonFin Jeu::getRaisonFin() const{
    return raisonFin;
}
