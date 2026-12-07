#ifndef REGLECONWAY_H
#define REGLECONWAY_H

#include "Regle.h"

class RegleConway : public Regle
{
public :

    bool calculerEtatSuivant(bool vivante, int nb) const override;
};

#endif
