#ifndef REGLE_H
#define REGLE_H

class Regle
{
public :

    virtual ~Regle() = default;

    virtual bool calculerEtatSuivant(bool vivante, int nb) const = 0;
};

#endif
