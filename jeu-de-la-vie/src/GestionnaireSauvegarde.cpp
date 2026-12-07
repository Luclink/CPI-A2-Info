#include "GestionnaireSauvegarde.h"
#include "GestionnaireFichier.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace std;


GestionnaireSauvegarde::GestionnaireSauvegarde(const string& ch) : chemin(ch) {}


bool GestionnaireSauvegarde::existe() const {
    return filesystem::exists(chemin);
}


void GestionnaireSauvegarde::sauvegarder(const Grille& g, int iteration) const {
    ofstream fichier(chemin);
    if (!fichier) {
        throw runtime_error("impossible d'écrire la sauvegarde \"" + chemin + "\"");
    }
    fichier << iteration << "\n";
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
    return GestionnaireFichier::lire(fichier);
}


void GestionnaireSauvegarde::supprimer() const {
    filesystem::remove(chemin);
}
