#include "Jeu.h"
#include <stdexcept>
#include <vector>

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


RaisonFin Jeu::lancer(Affichage& aff) {
    aff.afficher(grille, iteration);

    while (!estTermine() && aff.estActif()) {
        if (appliquerMotifs(aff)) {
            aff.afficher(grille, iteration);
        }
        else {
            iterer();
            aff.afficher(grille, iteration);
        }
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
    historique.fermer();
    return raisonFin;
}


void Jeu::iterer() {
    bool aChange = grille.evoluer(*regle);
    iteration++;
    stable = !aChange;
    historique.enregistrer(grille, iteration);
}


bool Jeu::appliquerMotifs(Affichage& aff) {
    vector<PlacementMotif> demandes = aff.recupererMotifs();
    for (const PlacementMotif& p : demandes) {
        grille.placerMotif(Motif::catalogue().at(p.motif), p.ligne, p.colonne);
    }
    if (!demandes.empty()) {
        stable = false;
    }
    return !demandes.empty();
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
