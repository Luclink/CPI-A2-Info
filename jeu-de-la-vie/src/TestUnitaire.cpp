#include "TestUnitaire.h"
#include "EtatVivant.h"
#include "GestionnaireFichier.h"
#include "Historique.h"
#include "RegleConway.h"
#include <cstdio>
#include <iostream>
#include <sstream>

using namespace std;


Grille TestUnitaire::creerGrille(const vector<string>& motif) {
    Grille g(motif.size(), motif[0].size());
    for (size_t l = 0; l < motif.size(); l++) {
        for (size_t c = 0; c < motif[l].size(); c++) {
            if (motif[l][c] == '1') {
                g.definirCellule(l, c, make_unique<EtatVivant>());
            }
        }
    }
    return g;
}


bool TestUnitaire::afficherResultat(const string& nom, bool ok) {
    cout
        << (ok ? "[OK]     " : "[ECHEC]  ") << nom << endl;
    return ok;
}


bool TestUnitaire::verifier(Grille initiale, const Grille& attendue, int nbIterations) {
    RegleConway regle;
    for (int i = 0; i < nbIterations; i++) {
        initiale.evoluer(regle);
    }
    return initiale == attendue;
}


bool TestUnitaire::lancerTous() {
    bool toutOk = true;

    Grille clignotantH = creerGrille({
        "00000",
        "00000",
        "01110",
        "00000",
        "00000"});
    Grille clignotantV = creerGrille({
        "00000",
        "00100",
        "00100",
        "00100",
        "00000"});
    toutOk &= afficherResultat("Clignotant : vertical apres 1 iteration", verifier(clignotantH, clignotantV, 1));
    toutOk &= afficherResultat("Clignotant : revient a l'horizontale apres 2 iterations", verifier(clignotantH, clignotantH, 2));

    Grille bloc = creerGrille({
        "0000",
        "0110",
        "0110",
        "0000"});
    toutOk &= afficherResultat("Bloc : identique apres 10 iterations", verifier(bloc, bloc, 10));

    Grille isolee = creerGrille({
        "000",
        "010",
        "000"});
    Grille vide = creerGrille({
        "000",
        "000",
        "000"});
    toutOk &= afficherResultat("Cellule isolee : meurt apres 1 iteration", verifier(isolee, vide, 1));

    Grille planeur = creerGrille({
        "0010000000",
        "0001000000",
        "0111000000",
        "0000000000",
        "0000000000"});
    Grille planeurDeplace = creerGrille({
        "0000000000",
        "0001000000",
        "0000100000",
        "0011100000",
        "0000000000"});
    toutOk &= afficherResultat("Planeur de l'enonce : decale d'une case en diagonale apres 4 iterations",
                               verifier(planeur, planeurDeplace, 4));

    RegleConway regle;
    Grille blocCopie = bloc;
    toutOk &= afficherResultat("Arret automatique : evoluer() signale qu'un bloc ne change plus",
                               !blocCopie.evoluer(regle));
    Grille clignotantCopie = clignotantH;
    toutOk &= afficherResultat("Arret automatique : evoluer() signale qu'un clignotant change",
                               clignotantCopie.evoluer(regle));

    stringstream flux;
    GestionnaireFichier::ecrire(planeur, flux);
    toutOk &= afficherResultat("Fichier : ecrire puis lire redonne la meme grille",
                               GestionnaireFichier::lire(flux) == planeur);

    stringstream fluxInvalide("2 2\n1 0\n0 7\n");
    bool erreurDetectee = false;
    try {
        GestionnaireFichier::lire(fluxInvalide);
    }
    catch (const exception&) {
        erreurDetectee = true;
    }
    toutOk &= afficherResultat("Fichier : une valeur autre que 0 ou 1 est refusee", erreurDetectee);

    Grille editee(3, 3);
    editee.definirVivante(1, 1, true);
    editee.definirVivante(0, 2, true);
    bool placementOk = editee.compterVivantes() == 2 && editee.getCellule(1, 1).estVivante();
    editee.vider();
    toutOk &= afficherResultat("Placement : definirVivante() puis vider()", placementOk && editee.compterVivantes() == 0);

    Grille agrandie = bloc.redimensionner(8, 8);
    Grille reduite = bloc.redimensionner(2, 2);
    bool agrandieOk = agrandie.getLignes() == 8 && agrandie.compterVivantes() == 4 && agrandie.getCellule(3, 3).estVivante();
    bool reduiteOk = reduite.getColonnes() == 2 && reduite.compterVivantes() == 4;
    toutOk &= afficherResultat("Taille : redimensionner() garde le motif centre", agrandieOk && reduiteOk);

    Grille torique = creerGrille({
        "00000",
        "00000",
        "00000",
        "00000",
        "11100"});
    Grille toriqueApres = creerGrille({
        "01000",
        "00000",
        "00000",
        "01000",
        "01000"});
    torique.setTorique(true);
    toriqueApres.setTorique(true);
    toutOk &= afficherResultat("Torique : un clignotant sur le bord deborde de l'autre cote", verifier(torique, toriqueApres, 1));

    Grille planeurTorique(6, 6, true);
    planeurTorique.placerMotif(Motif::catalogue()[0], 1, 1);
    Grille planeurRevenu = planeurTorique;
    toutOk &= afficherResultat("Torique : un planeur revient a sa place apres 24 iterations sur 6 x 6",
                               verifier(planeurTorique, planeurRevenu, 24));

    Grille avecMotif(10, 10);
    avecMotif.placerMotif(Motif::catalogue()[2], 5, 5);
    toutOk &= afficherResultat("Motifs : placerMotif() pose un bloc de 4 cellules",
                               avecMotif.compterVivantes() == 4 && avecMotif.getCellule(5, 5).estVivante());

    const string cheminTest = "test_historique_tmp.txt";
    {
        Historique h(cheminTest, false);
        h.enregistrer(clignotantH, 0);
        h.enregistrer(clignotantV, 1);
        h.fermer();
    }
    vector<Generation> relues = Historique::lire(cheminTest);
    Historique::reecrire(cheminTest, relues, 0);
    bool reecritOk = Historique::lire(cheminTest).size() == 1;
    remove(cheminTest.c_str());
    toutOk &= afficherResultat("Historique : on relit les generations enregistrees",
                               relues.size() == 2 && relues[1].getNumero() == 1 && relues[1].versGrille() == clignotantV);
    toutOk &= afficherResultat("Historique : reecrire() garde les generations jusqu'a l'iteration choisie", reecritOk);

    cout
        << (toutOk ? "Tous les tests sont passes." : "Certains tests ont echoue.") << endl;
    return toutOk;
}
