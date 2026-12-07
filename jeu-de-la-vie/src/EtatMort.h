#ifndef ETATMORT_H
#define ETATMORT_H

#include "EtatCellule.h"

class EtatMort : public EtatCellule
{
public :

    bool estVivante() const override;
    std::unique_ptr<EtatCellule> evoluer(int nb, const Regle& regle) const override;
    std::unique_ptr<EtatCellule> cloner() const override;
};

#endif
