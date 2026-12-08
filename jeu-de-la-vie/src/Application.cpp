#include "Application.h"
#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "GestionnaireFichier.h"
#include "Historique.h"
#include "Jeu.h"
#include "RegleConway.h"
#include <filesystem>
#include <memory>
#include <vector>

using namespace std;


Application::Application(const string& ch, const string& m, int nb, bool tor)
    : chemin(ch), mode(m), n(nb), torique(tor), sauvegarde(GestionnaireSauvegarde::cheminPour(ch)),
      cheminHistorique(Historique::cheminPour(ch)) {}


void Application::executer() {
    if (mode == "console") {
        lancerConsole();
    }
    else {
        lancerGraphique();
    }
}


void Application::lancerConsole() {
    AffichageConsole aff(chemin);
    Grille g = GestionnaireFichier::charger(chemin);
    g.setTorique(torique);
    jouer(aff, g, 0, false);
}


void Application::lancerGraphique() {
    Grille grilleFichier = GestionnaireFichier::charger(chemin);
    AffichageGraphique aff;
    string nomFichier = filesystem::path(chemin).filename().string();
    int lignes = grilleFichier.getLignes();
    int colonnes = grilleFichier.getColonnes();

    while (!aff.estFermee()) {
        ChoixMenu choix = aff.afficherMenu(nomFichier, sauvegarde.existe(), filesystem::exists(cheminHistorique));

        if (choix == ChoixMenu::NOUVEAU) {
            if (aff.choisirTaille(lignes, colonnes, torique, grilleFichier.getLignes(), grilleFichier.getColonnes())) {
                Grille g = grilleFichier.redimensionner(lignes, colonnes);
                g.setTorique(torique);
                if (aff.editerGrille(g)) {
                    jouer(aff, g, 0, true);
                }
            }
        }
        else if (choix == ChoixMenu::CONTINUER) {
            int iteration = 0;
            Grille g = sauvegarde.charger(iteration);
            torique = g.estTorique();
            jouer(aff, g, iteration, true);
        }
        else if (choix == ChoixMenu::HISTORIQUE) {
            aff.afficherMessage("Chargement de l'historique...");
            vector<Generation> generations = Historique::lire(cheminHistorique);
            int position = aff.afficherHistorique(generations);
            if (position >= 0) {
                Historique::reecrire(cheminHistorique, generations, position);
                Grille g = generations[position].versGrille();
                g.setTorique(torique);
                jouer(aff, g, generations[position].getNumero(), true);
            }
        }
    }
}


RaisonFin Application::jouer(Affichage& aff, Grille g, int iterDepart, bool avecSauvegarde) {
    Jeu jeu(std::move(g), make_unique<RegleConway>(), n, cheminHistorique, iterDepart);
    RaisonFin raison = jeu.lancer(aff);

    if (avecSauvegarde) {
        sauvegarde.sauvegarder(jeu.getGrille(), jeu.getIteration());
    }
    if (raison != RaisonFin::FERMETURE) {
        aff.annoncerFin(raison, jeu.getIteration());
    }
    return raison;
}
