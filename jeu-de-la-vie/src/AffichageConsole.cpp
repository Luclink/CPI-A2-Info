#include "AffichageConsole.h"
#include "GestionnaireFichier.h"
#include <filesystem>
#include <iostream>

using namespace std;


AffichageConsole::AffichageConsole(const string& fichierEntree) {
    filesystem::path p(fichierEntree);
    dossierSortie = (p.parent_path() / (p.stem().string() + "_out")).string();
    filesystem::create_directories(dossierSortie);
}


void AffichageConsole::viderDossier() const {
    for (const auto& entree : filesystem::directory_iterator(dossierSortie)) {
        if (entree.path().filename().string().rfind("iteration_", 0) == 0) {
            filesystem::remove(entree.path());
        }
    }
}


void AffichageConsole::afficher(const Grille& g, int iteration) {
    if (iteration == 0) {
        viderDossier();
    }
    string chemin = (filesystem::path(dossierSortie) / ("iteration_" + to_string(iteration) + ".txt")).string();
    GestionnaireFichier::sauvegarder(g, chemin);
    cout
        << "Iteration " << iteration
        << " ecrite dans " << chemin << endl;
}


bool AffichageConsole::estActif() const {
    return true;
}


void AffichageConsole::annoncerFin(RaisonFin raison, int iteration) {
    if (raison == RaisonFin::STABLE) {
        cout
            << "Arret automatique : la grille n'evolue plus (iteration " << iteration << ")." << endl;
    }
    else {
        cout
            << "Fin : nombre maximum d'iterations atteint (" << iteration << ")." << endl;
    }
}
