#include "EtatVivant.h"
#include "EtatMort.h"
#include "Regle.h"

using namespace std;


bool EtatVivant::estVivante() const {
    return true;
}


unique_ptr<EtatCellule> EtatVivant::evoluer(int nb, const Regle& regle) const {
    if (regle.calculerEtatSuivant(true, nb)) {
        return make_unique<EtatVivant>();
    }
    else {
        return make_unique<EtatMort>();
    }
}


unique_ptr<EtatCellule> EtatVivant::cloner() const {
    return make_unique<EtatVivant>();
}
