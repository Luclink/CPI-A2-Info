#ifndef MOTIF_H
#define MOTIF_H

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class Motif
{
private :

    std::string nom;
    std::vector<std::pair<int, int>> cellules;
    int hauteur;
    int largeur;

public :

    Motif(const std::string& n, const std::vector<std::pair<int, int>>& cel);

    const std::string& getNom() const;
    const std::vector<std::pair<int, int>>& getCellules() const;
    int getHauteur() const;
    int getLargeur() const;

    static const std::vector<Motif>& catalogue();
};

struct PlacementMotif
{
    std::size_t motif;
    int ligne;
    int colonne;
};

#endif
