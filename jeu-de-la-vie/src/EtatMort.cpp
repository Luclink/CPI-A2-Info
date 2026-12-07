#include "EtatMort.h"
#include "EtatVivant.h"
#include "Regle.h"

using namespace std;


bool EtatMort::estVivante() const {
    return false;
}


unique_ptr<EtatCellule> EtatMort::evoluer(int nb, const Regle& regle) const {
    if (regle.calculerEtatSuivant(false, nb)) {
        return make_unique<EtatVivant>();
    }
    else {
        return make_unique<EtatMort>();
    }
}


unique_ptr<EtatCellule> EtatMort::cloner() const {
    return make_unique<EtatMort>();
}
