#include "Historique.h"
#include "GestionnaireFichier.h"
#include <filesystem>
#include <stdexcept>

using namespace std;


Historique::Historique(const string& chemin, bool continuer) {
    if (continuer) {
        fichier.open(chemin, ios::app);
    }
    else {
        fichier.open(chemin, ios::trunc);
    }
    if (!fichier) {
        throw runtime_error("impossible d'ouvrir l'historique \"" + chemin + "\"");
    }
}


string Historique::cheminPour(const string& fichierEntree) {
    filesystem::path p(fichierEntree);
    return (p.parent_path() / (p.stem().string() + "_historique.txt")).string();
}


void Historique::enregistrer(const Grille& g, int iteration) {
    fichier << "Generation " << iteration << "\n";
    GestionnaireFichier::ecrire(g, fichier);
    fichier << "\n";
    fichier.flush();
}


void Historique::fermer() {
    if (fichier.is_open()) {
        fichier.close();
    }
}
