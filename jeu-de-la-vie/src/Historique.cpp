#include "Historique.h"
#include "GestionnaireFichier.h"
#include <filesystem>
#include <fstream>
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


vector<Generation> Historique::lire(const string& chemin) {
    ifstream flux(chemin);
    if (!flux) {
        throw runtime_error("impossible d'ouvrir l'historique \"" + chemin + "\"");
    }
    vector<Generation> generations;
    string mot;
    while (flux >> mot) {
        int numero;
        int lg;
        int col;
        if (mot != "Generation" || !(flux >> numero >> lg >> col) || lg <= 0 || col <= 0) {
            throw runtime_error("historique corrompu : \"Generation <numero>\" puis la taille attendus");
        }
        vector<bool> vivantes(lg * col);
        for (int i = 0; i < lg * col; i++) {
            char valeur;
            if (!(flux >> valeur) || (valeur != '0' && valeur != '1')) {
                throw runtime_error("historique corrompu : 0 ou 1 attendu (génération " + to_string(numero) + ")");
            }
            vivantes[i] = (valeur == '1');
        }
        generations.push_back(Generation(numero, lg, col, vivantes));
    }
    return generations;
}


void Historique::reecrire(const string& chemin, const vector<Generation>& generations, size_t jusqua) {
    Historique h(chemin, false);
    for (size_t i = 0; i <= jusqua && i < generations.size(); i++) {
        h.enregistrer(generations[i].versGrille(), generations[i].getNumero());
    }
    h.fermer();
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
