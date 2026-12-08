#include "RegleConway.h"


bool RegleConway::calculerEtatSuivant(bool vivante, int nb) const {
    if (vivante) {
        return nb == 2 || nb == 3;
    }
    else {
        return nb == 3;
    }
}
