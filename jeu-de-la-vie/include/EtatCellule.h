#ifndef ETATCELLULE_H
#define ETATCELLULE_H

#include <memory>

class Regle;

class EtatCellule
{
public :

    virtual ~EtatCellule() = default;

    virtual bool estVivante() const = 0;
    virtual std::unique_ptr<EtatCellule> evoluer(int nb, const Regle& regle) const = 0;
    virtual std::unique_ptr<EtatCellule> cloner() const = 0;
};

#endif
