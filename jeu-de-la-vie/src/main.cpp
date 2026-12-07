#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "GestionnaireFichier.h"
#include "GestionnaireSauvegarde.h"
#include "Historique.h"
#include "Jeu.h"
#include "RegleConway.h"
#include "TestUnitaire.h"
#include <iostream>
#include <memory>
#include <string>

using namespace std;

const int ITERATIONS_PAR_DEFAUT = 100;
const string FICHIER_SAUVEGARDE = "sauvegarde.txt";


void afficherUsage(const string& programme) {
    cerr
        << "Usage : " << programme << " <fichier> [console|graphique] [nombre_iterations]" << endl
        << "        " << programme << " --test" << endl
        << "Par defaut : mode graphique, " << ITERATIONS_PAR_DEFAUT << " iterations." << endl;
}


int main(int argc, char* argv[])
{
    if (argc == 2 && string(argv[1]) == "--test") {
        return TestUnitaire::lancerTous() ? 0 : 1;
    }
    if (argc < 2 || argc > 4) {
        afficherUsage(argv[0]);
        return 1;
    }

    string chemin = argv[1];
    string mode = (argc >= 3) ? argv[2] : "graphique";
    int n = ITERATIONS_PAR_DEFAUT;
    if (argc == 4) {
        try {
            n = stoi(argv[3]);
        }
        catch (const exception&) {
            n = -1;
        }
    }
    if ((mode != "console" && mode != "graphique") || n <= 0) {
        afficherUsage(argv[0]);
        return 1;
    }

    try {
        unique_ptr<Affichage> affichage;
        if (mode == "console") {
            affichage = make_unique<AffichageConsole>(chemin);
        }
        else {
            affichage = make_unique<AffichageGraphique>();
        }

        GestionnaireSauvegarde sauvegarde(FICHIER_SAUVEGARDE);
        bool reprendre = false;
        if (sauvegarde.existe()) {
            reprendre = affichage->demanderReprise();
            if (!affichage->estActif()) {
                return 0;
            }
        }

        int iterationDepart = 0;
        Grille grille = reprendre ? sauvegarde.charger(iterationDepart) : GestionnaireFichier::charger(chemin);

        Jeu jeu(std::move(grille), make_unique<RegleConway>(), n, Historique::cheminPour(chemin), iterationDepart);
        jeu.lancer(*affichage, sauvegarde);
    }
    catch (const exception& e) {
        cerr
            << "Erreur : " << e.what() << endl;
        return 1;
    }
    return 0;
}
