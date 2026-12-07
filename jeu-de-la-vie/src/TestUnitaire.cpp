#include "TestUnitaire.h"
#include "EtatVivant.h"
#include "GestionnaireFichier.h"
#include "RegleConway.h"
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

    cout
        << (toutOk ? "Tous les tests sont passes." : "Certains tests ont echoue.") << endl;
    return toutOk;
}
