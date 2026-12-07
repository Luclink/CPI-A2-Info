#include "Cellule.h"
#include <stdexcept>

using namespace std;


Cellule::Cellule(unique_ptr<EtatCellule> e) : etat(std::move(e)), etatSuivant(nullptr) {
    if (!etat) {
        throw invalid_argument("une cellule doit avoir un état");
    }
}


Cellule::Cellule(const Cellule& autre) : etat(autre.etat->cloner()), etatSuivant(nullptr) {}


Cellule& Cellule::operator=(const Cellule& autre) {
    if (this != &autre) {
        etat = autre.etat->cloner();
        etatSuivant.reset();
    }
    return *this;
}


bool Cellule::estVivante() const {
    return etat->estVivante();
}


void Cellule::setEtat(unique_ptr<EtatCellule> e) {
    if (!e) {
        throw invalid_argument("une cellule doit avoir un état");
    }
    etat = std::move(e);
}


void Cellule::preparerEvolution(int nb, const Regle& regle) {
    etatSuivant = etat->evoluer(nb, regle);
}


bool Cellule::appliquerEvolution() {
    if (!etatSuivant) {
        return false;
    }
    bool change = etat->estVivante() != etatSuivant->estVivante();
    etat = std::move(etatSuivant);
    return change;
}
