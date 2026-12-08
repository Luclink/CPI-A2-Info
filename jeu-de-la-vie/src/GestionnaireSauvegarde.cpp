#include "GestionnaireSauvegarde.h"
#include "GestionnaireFichier.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace std;


GestionnaireSauvegarde::GestionnaireSauvegarde(const string& ch) : chemin(ch) {}


string GestionnaireSauvegarde::cheminPour(const string& fichierEntree) {
    filesystem::path p(fichierEntree);
    return (p.parent_path() / (p.stem().string() + "_sauvegarde.txt")).string();
}


bool GestionnaireSauvegarde::existe() const {
    return filesystem::exists(chemin);
}


void GestionnaireSauvegarde::sauvegarder(const Grille& g, int iteration) const {
    ofstream fichier(chemin);
    if (!fichier) {
        throw runtime_error("impossible d'écrire la sauvegarde \"" + chemin + "\"");
    }
    fichier << iteration << (g.estTorique() ? " torique" : "") << "\n";
    GestionnaireFichier::ecrire(g, fichier);
}


Grille GestionnaireSauvegarde::charger(int& iteration) const {
    ifstream fichier(chemin);
    if (!fichier) {
        throw runtime_error("impossible d'ouvrir la sauvegarde \"" + chemin + "\"");
    }
    if (!(fichier >> iteration) || iteration < 0) {
        throw runtime_error("sauvegarde corrompue : numéro d'itération invalide");
    }
    bool torique = false;
    fichier >> ws;
    if (fichier.peek() == 't') {
        string mot;
        fichier >> mot;
        torique = (mot == "torique");
    }
    Grille g = GestionnaireFichier::lire(fichier);
    g.setTorique(torique);
    return g;
}

