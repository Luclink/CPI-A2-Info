#include "AffichageGraphique.h"
#include <algorithm>
#include <stdexcept>

using namespace std;

const string CHEMIN_POLICE = "C:/Windows/Fonts/arial.ttf";
const int VITESSE_MIN = 1;
const int VITESSE_MAX = 60;
const float HAUTEUR_BARRE = 80;
const float HAUTEUR_FRISE = 50;
const float LARGEUR_CURSEUR = 300;
const float LARGEUR_BOUTON = 320;
const float HAUTEUR_BOUTON = 64;
const float TAILLE_CELLULE_MAX = 60;
const unsigned int LARGEUR_FENETRE = 1280;
const unsigned int HAUTEUR_FENETRE = 800;
const int TAILLE_GRILLE_MIN = 3;
const int LIGNES_MAX = 200;
const int COLONNES_MAX = 300;

const sf::Color COULEUR_FOND(20, 20, 20);
const sf::Color COULEUR_BARRE(38, 38, 42);
const sf::Color COULEUR_MORTE(45, 45, 45);
const sf::Color COULEUR_VIVANTE(240, 240, 240);
const sf::Color COULEUR_ACCENT(90, 140, 210);
const sf::Color COULEUR_TEXTE_DISCRET(160, 160, 160);


AffichageGraphique::AffichageGraphique(int generationsParSeconde)
    : pleinEcran(true), vitesse(generationsParSeconde), glisseCurseur(false), enPause(false), ferme(false),
      retourMenu(false), iterationCourante(0), grilleCourante(nullptr), tailleCellule(10), hauteurBas(HAUTEUR_BARRE), origine(0, 0) {
    vitesse = max(VITESSE_MIN, min(VITESSE_MAX, vitesse));
    if (!police.loadFromFile(CHEMIN_POLICE)) {
        throw runtime_error("police introuvable : " + CHEMIN_POLICE);
    }
    ouvrirFenetre();
}


void AffichageGraphique::ouvrirFenetre() {
    if (pleinEcran) {
        fenetre.create(sf::VideoMode::getDesktopMode(), "Jeu de la vie", sf::Style::Fullscreen);
    }
    else {
        fenetre.create(sf::VideoMode(LARGEUR_FENETRE, HAUTEUR_FENETRE), "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
    }
    fenetre.setVerticalSyncEnabled(false);
}


void AffichageGraphique::basculerPleinEcran() {
    pleinEcran = !pleinEcran;
    ouvrirFenetre();
    if (grilleCourante != nullptr) {
        calculerDisposition(*grilleCourante);
    }
}


void AffichageGraphique::calculerDisposition(const Grille& g) {
    float zoneHauteur = hauteur() - hauteurBas;
    tailleCellule = min(largeur() / g.getColonnes(), zoneHauteur / g.getLignes());
    tailleCellule = max(2.0f, min(TAILLE_CELLULE_MAX, tailleCellule));
    origine.x = (largeur() - g.getColonnes() * tailleCellule) / 2;
    origine.y = (zoneHauteur - g.getLignes() * tailleCellule) / 2;
}


sf::Time AffichageGraphique::delai() const {
    return sf::milliseconds(1000 / vitesse);
}


float AffichageGraphique::largeur() const {
    return fenetre.getSize().x;
}


float AffichageGraphique::hauteur() const {
    return fenetre.getSize().y;
}


sf::FloatRect AffichageGraphique::zoneCurseur() const {
    return sf::FloatRect(largeur() - LARGEUR_CURSEUR - 40, hauteur() - HAUTEUR_BARRE / 2 - 4, LARGEUR_CURSEUR, 8);
}


sf::FloatRect AffichageGraphique::zoneFrise() const {
    return sf::FloatRect(30, hauteur() - HAUTEUR_BARRE - HAUTEUR_FRISE / 2 - 4, largeur() - 340, 8);
}


sf::FloatRect AffichageGraphique::zoneReprendre() const {
    return sf::FloatRect(largeur() - 270, hauteur() - HAUTEUR_BARRE - HAUTEUR_FRISE + 7, 240, 36);
}


size_t AffichageGraphique::positionSurFrise(float x, size_t nombre) const {
    sf::FloatRect zone = zoneFrise();
    float t = (x - zone.left) / zone.width;
    t = max(0.0f, min(1.0f, t));
    return static_cast<size_t>(t * (nombre - 1) + 0.5f);
}


void AffichageGraphique::dessinerFrise(size_t position, size_t nombre) {
    sf::RectangleShape fond(sf::Vector2f(largeur(), HAUTEUR_FRISE));
    fond.setPosition(0, hauteur() - HAUTEUR_BARRE - HAUTEUR_FRISE);
    fond.setFillColor(sf::Color(30, 30, 34));
    fenetre.draw(fond);

    sf::FloatRect zone = zoneFrise();
    sf::RectangleShape piste(sf::Vector2f(zone.width, zone.height));
    piste.setPosition(zone.left, zone.top);
    piste.setFillColor(sf::Color(80, 80, 85));
    fenetre.draw(piste);

    float t = (nombre > 1) ? static_cast<float>(position) / (nombre - 1) : 0.0f;
    sf::RectangleShape rempli(sf::Vector2f(zone.width * t, zone.height));
    rempli.setPosition(zone.left, zone.top);
    rempli.setFillColor(sf::Color(230, 160, 60));
    fenetre.draw(rempli);

    sf::CircleShape bouton(11);
    bouton.setOrigin(11, 11);
    bouton.setPosition(zone.left + zone.width * t, zone.top + zone.height / 2);
    bouton.setFillColor(sf::Color::White);
    fenetre.draw(bouton);
}


void AffichageGraphique::reglerVitesse(float x) {
    sf::FloatRect zone = zoneCurseur();
    float t = (x - zone.left) / zone.width;
    t = max(0.0f, min(1.0f, t));
    vitesse = VITESSE_MIN + static_cast<int>(t * (VITESSE_MAX - VITESSE_MIN) + 0.5f);
}


bool AffichageGraphique::traiterEvenementCommun(const sf::Event& e, bool avecCurseur) {
    if (e.type == sf::Event::Closed) {
        fenetre.close();
        ferme = true;
        return true;
    }
    if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::F11) {
        basculerPleinEcran();
        return true;
    }
    if (!avecCurseur) {
        return false;
    }
    if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
        sf::FloatRect zone = zoneCurseur();
        sf::FloatRect zoneClic(zone.left - 12, zone.top - 18, zone.width + 24, zone.height + 36);
        if (zoneClic.contains(e.mouseButton.x, e.mouseButton.y)) {
            glisseCurseur = true;
            reglerVitesse(e.mouseButton.x);
            return true;
        }
    }
    else if (e.type == sf::Event::MouseMoved && glisseCurseur) {
        reglerVitesse(e.mouseMove.x);
        return true;
    }
    else if (e.type == sf::Event::MouseButtonReleased && glisseCurseur) {
        glisseCurseur = false;
        return true;
    }
    else if (e.type == sf::Event::KeyPressed && (e.key.code == sf::Keyboard::Up || e.key.code == sf::Keyboard::Add)) {
        vitesse = min(VITESSE_MAX, vitesse + 1);
        return true;
    }
    else if (e.type == sf::Event::KeyPressed && (e.key.code == sf::Keyboard::Down || e.key.code == sf::Keyboard::Subtract)) {
        vitesse = max(VITESSE_MIN, vitesse - 1);
        return true;
    }
    return false;
}


bool AffichageGraphique::celluleSous(int x, int y, const Grille& g, int& l, int& c) const {
    float rx = x - origine.x;
    float ry = y - origine.y;
    if (rx < 0 || ry < 0) {
        return false;
    }
    l = static_cast<int>(ry / tailleCellule);
    c = static_cast<int>(rx / tailleCellule);
    return l < g.getLignes() && c < g.getColonnes();
}


void AffichageGraphique::celluleVisee(const Grille& g, int& l, int& c) const {
    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);
    if (!celluleSous(souris.x, souris.y, g, l, c)) {
        l = g.getLignes() / 2;
        c = g.getColonnes() / 2;
    }
}


int AffichageGraphique::toucheVersMotif(sf::Keyboard::Key touche) const {
    int index = -1;
    if (touche >= sf::Keyboard::Num1 && touche <= sf::Keyboard::Num9) {
        index = touche - sf::Keyboard::Num1;
    }
    else if (touche >= sf::Keyboard::Numpad1 && touche <= sf::Keyboard::Numpad9) {
        index = touche - sf::Keyboard::Numpad1;
    }
    if (index >= static_cast<int>(Motif::catalogue().size())) {
        index = -1;
    }
    return index;
}


string AffichageGraphique::aideMotifs() const {
    string aide = "Motifs (sous la souris) :";
    for (size_t i = 0; i < Motif::catalogue().size(); i++) {
        aide += "  " + to_string(i + 1) + " " + Motif::catalogue()[i].getNom();
    }
    return aide;
}


vector<PlacementMotif> AffichageGraphique::recupererMotifs() {
    vector<PlacementMotif> demandes = motifsEnAttente;
    motifsEnAttente.clear();
    return demandes;
}


void AffichageGraphique::dessinerTexte(const string& texte, float x, float y, unsigned int taille, sf::Color couleur) {
    sf::Text t(sf::String::fromUtf8(texte.begin(), texte.end()), police, taille);
    t.setFillColor(couleur);
    t.setPosition(x, y);
    fenetre.draw(t);
}


void AffichageGraphique::dessinerTexteCentre(const string& texte, float y, unsigned int taille, sf::Color couleur) {
    sf::Text t(sf::String::fromUtf8(texte.begin(), texte.end()), police, taille);
    t.setFillColor(couleur);
    t.setPosition((largeur() - t.getLocalBounds().width) / 2, y);
    fenetre.draw(t);
}


void AffichageGraphique::dessinerGrille(const Grille& g) {
    float espace = (tailleCellule >= 4) ? 1.0f : 0.0f;
    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - espace, tailleCellule - espace));
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            if (g.getCellule(l, c).estVivante()) {
                cellule.setFillColor(COULEUR_VIVANTE);
            }
            else {
                cellule.setFillColor(COULEUR_MORTE);
            }
            cellule.setPosition(origine.x + c * tailleCellule, origine.y + l * tailleCellule);
            fenetre.draw(cellule);
        }
    }
}


void AffichageGraphique::dessinerBarre(const string& info, const string& aide, bool avecCurseur) {
    float y = hauteur() - HAUTEUR_BARRE;
    sf::RectangleShape fond(sf::Vector2f(largeur(), HAUTEUR_BARRE));
    fond.setPosition(0, y);
    fond.setFillColor(COULEUR_BARRE);
    fenetre.draw(fond);

    dessinerTexte(info, 20, y + 12, 22, sf::Color::White);
    dessinerTexte(aide, 20, y + 46, 15, COULEUR_TEXTE_DISCRET);

    if (avecCurseur) {
        sf::FloatRect zone = zoneCurseur();
        string libelle = "Vitesse : " + to_string(vitesse) + " génération" + (vitesse > 1 ? "s" : "") + " / s";
        sf::Text texte(sf::String::fromUtf8(libelle.begin(), libelle.end()), police, 18);
        texte.setPosition(zone.left - texte.getLocalBounds().width - 25, zone.top - 14);
        fenetre.draw(texte);

        sf::RectangleShape piste(sf::Vector2f(zone.width, zone.height));
        piste.setPosition(zone.left, zone.top);
        piste.setFillColor(sf::Color(80, 80, 85));
        fenetre.draw(piste);

        float t = static_cast<float>(vitesse - VITESSE_MIN) / (VITESSE_MAX - VITESSE_MIN);
        sf::RectangleShape rempli(sf::Vector2f(zone.width * t, zone.height));
        rempli.setPosition(zone.left, zone.top);
        rempli.setFillColor(COULEUR_ACCENT);
        fenetre.draw(rempli);

        sf::CircleShape bouton(11);
        bouton.setOrigin(11, 11);
        bouton.setPosition(zone.left + zone.width * t, zone.top + zone.height / 2);
        bouton.setFillColor(glisseCurseur ? COULEUR_ACCENT : sf::Color::White);
        fenetre.draw(bouton);
    }
}


void AffichageGraphique::dessinerPartie() {
    fenetre.clear(COULEUR_FOND);
    if (grilleCourante != nullptr) {
        dessinerGrille(*grilleCourante);
    }
    string info = "Itération " + to_string(iterationCourante);
    if (grilleCourante != nullptr && grilleCourante->estTorique()) {
        info += "   —   torique";
    }
    if (enPause) {
        info += "   —   PAUSE";
    }
    dessinerBarre(info, "Espace : pause   |   Échap : menu   |   " + aideMotifs(), true);
    fenetre.display();
}


bool AffichageGraphique::dessinerBouton(const string& texte, float y, bool actif, sf::Vector2i souris) {
    sf::FloatRect zone((largeur() - LARGEUR_BOUTON) / 2, y, LARGEUR_BOUTON, HAUTEUR_BOUTON);
    return dessinerBouton(texte, zone, actif, souris, 26);
}


bool AffichageGraphique::dessinerBouton(const string& texte, sf::FloatRect zone, bool actif, sf::Vector2i souris, unsigned int taillePolice) {
    bool survole = actif && zone.contains(souris.x, souris.y);

    sf::RectangleShape bouton(sf::Vector2f(zone.width, zone.height));
    bouton.setPosition(zone.left, zone.top);
    bouton.setOutlineThickness(2);
    if (!actif) {
        bouton.setFillColor(sf::Color(50, 50, 50));
        bouton.setOutlineColor(sf::Color(70, 70, 70));
    }
    else if (survole) {
        bouton.setFillColor(COULEUR_ACCENT);
        bouton.setOutlineColor(sf::Color::White);
    }
    else {
        bouton.setFillColor(sf::Color(60, 100, 170));
        bouton.setOutlineColor(sf::Color(150, 180, 230));
    }
    fenetre.draw(bouton);

    sf::Text etiquette(sf::String::fromUtf8(texte.begin(), texte.end()), police, taillePolice);
    etiquette.setFillColor(actif ? sf::Color::White : sf::Color(120, 120, 120));
    sf::FloatRect bornes = etiquette.getLocalBounds();
    etiquette.setPosition(zone.left + (zone.width - bornes.width) / 2 - bornes.left,
                          zone.top + (zone.height - bornes.height) / 2 - bornes.top);
    fenetre.draw(etiquette);
    return survole;
}


void AffichageGraphique::afficher(const Grille& g, int iteration) {
    if (!estActif()) {
        return;
    }
    grilleCourante = &g;
    iterationCourante = iteration;
    calculerDisposition(g);
    dessinerPartie();

    sf::Clock horloge;
    while (estActif() && motifsEnAttente.empty() && (enPause || horloge.getElapsedTime() < delai())) {
        bool redessiner = false;
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (traiterEvenementCommun(evenement, true)) {
                redessiner = true;
            }
            else if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Escape) {
                    retourMenu = true;
                }
                else if (evenement.key.code == sf::Keyboard::Space) {
                    enPause = !enPause;
                    redessiner = true;
                }
                else if (toucheVersMotif(evenement.key.code) >= 0) {
                    int l;
                    int c;
                    celluleVisee(g, l, c);
                    motifsEnAttente.push_back({static_cast<size_t>(toucheVersMotif(evenement.key.code)), l, c});
                }
            }
        }
        if (redessiner && estActif()) {
            dessinerPartie();
        }
        sf::sleep(sf::milliseconds(2));
    }
}


bool AffichageGraphique::estActif() const {
    return !ferme && !retourMenu;
}


void AffichageGraphique::afficherMessage(const string& message) {
    fenetre.clear(COULEUR_FOND);
    dessinerTexteCentre(message, hauteur() / 2 - 20, 30, sf::Color::White);
    fenetre.display();
}


bool AffichageGraphique::estFermee() const {
    return ferme;
}


void AffichageGraphique::annoncerFin(RaisonFin raison, int iteration) {
    string message;
    if (raison == RaisonFin::STABLE) {
        message = "Arrêt automatique : la grille n'évolue plus (itération " + to_string(iteration) + ")";
    }
    else {
        message = "Fin : nombre maximum d'itérations atteint (" + to_string(iteration) + ")";
    }

    while (fenetre.isOpen()) {
        fenetre.clear(COULEUR_FOND);
        if (grilleCourante != nullptr) {
            dessinerGrille(*grilleCourante);
        }
        dessinerBarre(message, "Entrée, Échap ou clic : retour au menu   |   F11 : plein écran", false);
        fenetre.display();

        sf::Event evenement;
        if (!fenetre.waitEvent(evenement)) {
            break;
        }
        if (traiterEvenementCommun(evenement, false)) {
            continue;
        }
        if ((evenement.type == sf::Event::KeyPressed
             && (evenement.key.code == sf::Keyboard::Escape || evenement.key.code == sf::Keyboard::Enter))
            || evenement.type == sf::Event::MouseButtonPressed) {
            grilleCourante = nullptr;
            return;
        }
    }
    grilleCourante = nullptr;
}


ChoixMenu AffichageGraphique::afficherMenu(const string& nomFichier, bool continuerPossible, bool historiquePossible) {
    retourMenu = false;
    enPause = false;
    grilleCourante = nullptr;

    while (fenetre.isOpen()) {
        float yDepart = hauteur() * 0.32f;
        float pas = HAUTEUR_BOUTON + 22;
        sf::Vector2i souris = sf::Mouse::getPosition(fenetre);

        fenetre.clear(COULEUR_FOND);
        sf::Text titre("Jeu de la vie", police, 56);
        titre.setStyle(sf::Text::Bold);
        titre.setPosition((largeur() - titre.getLocalBounds().width) / 2, hauteur() * 0.12f);
        fenetre.draw(titre);
        string info = "Fichier : " + nomFichier;
        sf::Text sousTitre(sf::String::fromUtf8(info.begin(), info.end()), police, 20);
        sousTitre.setFillColor(COULEUR_TEXTE_DISCRET);
        sousTitre.setPosition((largeur() - sousTitre.getLocalBounds().width) / 2, hauteur() * 0.12f + 80);
        fenetre.draw(sousTitre);

        bool surNouveau = dessinerBouton("Nouveau", yDepart, true, souris);
        bool surContinuer = dessinerBouton("Continuer", yDepart + pas, continuerPossible, souris);
        bool surHistorique = dessinerBouton("Historique", yDepart + 2 * pas, historiquePossible, souris);
        bool surQuitter = dessinerBouton("Quitter", yDepart + 3 * pas, true, souris);

        string aide = "F11 : plein écran / fenêtre";
        sf::Text texteAide(sf::String::fromUtf8(aide.begin(), aide.end()), police, 16);
        texteAide.setFillColor(COULEUR_TEXTE_DISCRET);
        texteAide.setPosition((largeur() - texteAide.getLocalBounds().width) / 2, hauteur() - 50);
        fenetre.draw(texteAide);
        fenetre.display();

        sf::Event evenement;
        if (!fenetre.waitEvent(evenement)) {
            break;
        }
        if (traiterEvenementCommun(evenement, false)) {
            continue;
        }
        if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
            if (surNouveau) {
                return ChoixMenu::NOUVEAU;
            }
            else if (surContinuer) {
                return ChoixMenu::CONTINUER;
            }
            else if (surHistorique) {
                return ChoixMenu::HISTORIQUE;
            }
            else if (surQuitter) {
                fenetre.close();
            }
        }
        else if (evenement.type == sf::Event::KeyPressed) {
            sf::Keyboard::Key touche = evenement.key.code;
            if (touche == sf::Keyboard::Num1 || touche == sf::Keyboard::N) {
                return ChoixMenu::NOUVEAU;
            }
            else if (continuerPossible && (touche == sf::Keyboard::Num2 || touche == sf::Keyboard::C)) {
                return ChoixMenu::CONTINUER;
            }
            else if (historiquePossible && (touche == sf::Keyboard::Num3 || touche == sf::Keyboard::H)) {
                return ChoixMenu::HISTORIQUE;
            }
            else if (touche == sf::Keyboard::Num4 || touche == sf::Keyboard::Q || touche == sf::Keyboard::Escape) {
                fenetre.close();
            }
        }
    }
    ferme = true;
    return ChoixMenu::QUITTER;
}


bool AffichageGraphique::choisirTaille(int& lignes, int& colonnes, bool& torique, int lignesFichier, int colonnesFichier) {
    grilleCourante = nullptr;
    const int pas[4] = {-10, -1, 1, 10};
    const string libellesPas[4] = {"-10", "-1", "+1", "+10"};
    const int tailles[4][2] = {{lignesFichier, colonnesFichier}, {20, 30}, {50, 80}, {100, 160}};

    while (fenetre.isOpen()) {
        float cx = largeur() / 2;
        float y0 = hauteur() * 0.30f;
        sf::Vector2i souris = sf::Mouse::getPosition(fenetre);

        fenetre.clear(COULEUR_FOND);
        sf::Text titre("Taille de la grille", police, 48);
        titre.setStyle(sf::Text::Bold);
        titre.setPosition(cx - titre.getLocalBounds().width / 2, hauteur() * 0.10f);
        fenetre.draw(titre);
        dessinerTexteCentre(to_string(lignes) + " lignes × " + to_string(colonnes) + " colonnes  =  "
                            + to_string(lignes * colonnes) + " cellules", hauteur() * 0.10f + 75, 20, COULEUR_TEXTE_DISCRET);

        int pasLignes = -1;
        int pasColonnes = -1;
        for (int rangee = 0; rangee < 2; rangee++) {
            float y = y0 + rangee * 80;
            dessinerTexte(rangee == 0 ? "Lignes" : "Colonnes", cx - 380, y + 8, 28, sf::Color::White);
            dessinerTexte(to_string(rangee == 0 ? lignes : colonnes), cx - 170, y + 8, 28, COULEUR_ACCENT);
            for (int k = 0; k < 4; k++) {
                sf::FloatRect zone(cx - 60 + k * 75, y, 65, 50);
                if (dessinerBouton(libellesPas[k], zone, true, souris, 20)) {
                    if (rangee == 0) {
                        pasLignes = k;
                    }
                    else {
                        pasColonnes = k;
                    }
                }
            }
        }

        dessinerTexteCentre("Tailles prêtes", y0 + 165, 18, COULEUR_TEXTE_DISCRET);
        int tailleChoisie = -1;
        for (int k = 0; k < 4; k++) {
            string libelle = to_string(tailles[k][0]) + " × " + to_string(tailles[k][1]);
            if (k == 0) {
                libelle = "Fichier (" + libelle + ")";
            }
            sf::FloatRect zone(cx - 500 + k * 252, y0 + 195, 236, 50);
            if (dessinerBouton(libelle, zone, true, souris, 19)) {
                tailleChoisie = k;
            }
        }

        string libelleTorique = string("Grille torique : ") + (torique ? "OUI" : "non");
        bool surTorique = dessinerBouton(libelleTorique, sf::FloatRect(cx - 160, y0 + 272, 320, 50), true, souris, 20);
        bool surValider = dessinerBouton("Valider", sf::FloatRect(cx - 160, y0 + 345, 320, 64), true, souris, 26);
        bool surRetour = dessinerBouton("Retour au menu", sf::FloatRect(cx - 160, y0 + 422, 320, 56), true, souris, 22);
        dessinerTexteCentre("Flèches haut/bas : lignes   |   gauche/droite : colonnes   |   T : torique   |   Entrée : valider   |   Échap : menu",
                            hauteur() - 50, 16, COULEUR_TEXTE_DISCRET);
        fenetre.display();

        sf::Event evenement;
        if (!fenetre.waitEvent(evenement)) {
            break;
        }
        if (traiterEvenementCommun(evenement, false)) {
            continue;
        }
        if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
            if (pasLignes >= 0) {
                lignes += pas[pasLignes];
            }
            else if (pasColonnes >= 0) {
                colonnes += pas[pasColonnes];
            }
            else if (tailleChoisie >= 0) {
                lignes = tailles[tailleChoisie][0];
                colonnes = tailles[tailleChoisie][1];
            }
            else if (surTorique) {
                torique = !torique;
            }
            else if (surValider) {
                return true;
            }
            else if (surRetour) {
                return false;
            }
        }
        else if (evenement.type == sf::Event::KeyPressed) {
            sf::Keyboard::Key touche = evenement.key.code;
            if (touche == sf::Keyboard::Up) {
                lignes++;
            }
            else if (touche == sf::Keyboard::Down) {
                lignes--;
            }
            else if (touche == sf::Keyboard::Right) {
                colonnes++;
            }
            else if (touche == sf::Keyboard::Left) {
                colonnes--;
            }
            else if (touche == sf::Keyboard::T) {
                torique = !torique;
            }
            else if (touche == sf::Keyboard::Enter) {
                return true;
            }
            else if (touche == sf::Keyboard::Escape) {
                return false;
            }
        }
        lignes = max(TAILLE_GRILLE_MIN, min(LIGNES_MAX, lignes));
        colonnes = max(TAILLE_GRILLE_MIN, min(COLONNES_MAX, colonnes));
    }
    ferme = true;
    return false;
}


bool AffichageGraphique::editerGrille(Grille& g) {
    grilleCourante = &g;
    calculerDisposition(g);
    bool peindre = true;
    bool boutonEnfonce = false;

    while (fenetre.isOpen()) {
        fenetre.clear(COULEUR_FOND);
        dessinerGrille(g);
        dessinerBarre("Placez les cellules : " + to_string(g.compterVivantes()) + " vivante(s)" + (g.estTorique() ? "   —   torique" : ""),
                      "Clic : ajouter/retirer   |   clic droit : effacer   |   E : tout effacer   |   Entrée : lancer   |   Échap : menu   |   " + aideMotifs(),
                      true);
        fenetre.display();

        sf::Event evenement;
        if (!fenetre.waitEvent(evenement)) {
            break;
        }
        if (traiterEvenementCommun(evenement, true)) {
            continue;
        }
        int l;
        int c;
        if (evenement.type == sf::Event::MouseButtonPressed
            && celluleSous(evenement.mouseButton.x, evenement.mouseButton.y, g, l, c)) {
            if (evenement.mouseButton.button == sf::Mouse::Left) {
                peindre = !g.getCellule(l, c).estVivante();
            }
            else {
                peindre = false;
            }
            boutonEnfonce = true;
            g.definirVivante(l, c, peindre);
        }
        else if (evenement.type == sf::Event::MouseButtonReleased) {
            boutonEnfonce = false;
        }
        else if (evenement.type == sf::Event::MouseMoved && boutonEnfonce
                 && celluleSous(evenement.mouseMove.x, evenement.mouseMove.y, g, l, c)) {
            g.definirVivante(l, c, peindre);
        }
        else if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::Enter) {
                return true;
            }
            else if (evenement.key.code == sf::Keyboard::E) {
                g.vider();
            }
            else if (toucheVersMotif(evenement.key.code) >= 0) {
                celluleVisee(g, l, c);
                g.placerMotif(Motif::catalogue()[toucheVersMotif(evenement.key.code)], l, c);
            }
            else if (evenement.key.code == sf::Keyboard::Escape) {
                grilleCourante = nullptr;
                return false;
            }
        }
    }
    ferme = true;
    grilleCourante = nullptr;
    return false;
}


int AffichageGraphique::afficherHistorique(const vector<Generation>& generations) {
    if (generations.empty()) {
        return -1;
    }
    hauteurBas = HAUTEUR_BARRE + HAUTEUR_FRISE;
    size_t position = 0;
    bool lecture = false;
    bool glisseFrise = false;
    string saisie;
    int resultat = -1;
    bool termine = false;
    sf::Clock horloge;

    Grille affichee = generations[0].versGrille();
    size_t positionAffichee = 0;

    while (fenetre.isOpen() && !termine) {
        if (position != positionAffichee) {
            affichee = generations[position].versGrille();
            positionAffichee = position;
        }
        grilleCourante = &affichee;
        calculerDisposition(affichee);
        sf::Vector2i souris = sf::Mouse::getPosition(fenetre);

        fenetre.clear(COULEUR_FOND);
        dessinerGrille(affichee);
        dessinerFrise(position, generations.size());
        bool surReprendre = dessinerBouton("Reprendre d'ici", zoneReprendre(), true, souris, 18);
        string info = "Historique : itération " + to_string(generations[position].getNumero()) + "   (" + to_string(position + 1) + " / "
                      + to_string(generations.size()) + ")" + (lecture ? "   —   lecture" : "");
        if (!saisie.empty()) {
            info += "   —   aller à l'itération : " + saisie + "_";
        }
        dessinerBarre(info, "Frise ou ← → : naviguer   |   tapez un numéro + Entrée : aller à l'itération   |   R : reprendre d'ici   |   Espace : lecture   |   Échap : menu", true);
        fenetre.display();

        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::MouseButtonPressed && evenement.mouseButton.button == sf::Mouse::Left) {
                sf::FloatRect zone = zoneFrise();
                sf::FloatRect zoneClic(zone.left - 12, zone.top - 18, zone.width + 24, zone.height + 36);
                if (zoneClic.contains(evenement.mouseButton.x, evenement.mouseButton.y)) {
                    glisseFrise = true;
                    lecture = false;
                    position = positionSurFrise(evenement.mouseButton.x, generations.size());
                    continue;
                }
                if (surReprendre) {
                    resultat = static_cast<int>(position);
                    termine = true;
                    continue;
                }
            }
            if (evenement.type == sf::Event::MouseMoved && glisseFrise) {
                position = positionSurFrise(evenement.mouseMove.x, generations.size());
                continue;
            }
            if (evenement.type == sf::Event::MouseButtonReleased && glisseFrise) {
                glisseFrise = false;
                continue;
            }
            if (traiterEvenementCommun(evenement, true)) {
                continue;
            }
            if (evenement.type == sf::Event::TextEntered) {
                sf::Uint32 caractere = evenement.text.unicode;
                if (caractere >= '0' && caractere <= '9' && saisie.size() < 7) {
                    saisie += static_cast<char>(caractere);
                }
            }
            else if (evenement.type == sf::Event::KeyPressed) {
                sf::Keyboard::Key touche = evenement.key.code;
                if (touche == sf::Keyboard::Escape) {
                    if (!saisie.empty()) {
                        saisie.clear();
                    }
                    else {
                        termine = true;
                    }
                }
                else if (touche == sf::Keyboard::BackSpace && !saisie.empty()) {
                    saisie.pop_back();
                }
                else if (touche == sf::Keyboard::Enter && !saisie.empty()) {
                    int cible = stoi(saisie);
                    position = generations.size() - 1;
                    for (size_t i = 0; i < generations.size(); i++) {
                        if (generations[i].getNumero() >= cible) {
                            position = i;
                            break;
                        }
                    }
                    saisie.clear();
                    lecture = false;
                }
                else if (touche == sf::Keyboard::R) {
                    resultat = static_cast<int>(position);
                    termine = true;
                }
                else if (touche == sf::Keyboard::Right && position + 1 < generations.size()) {
                    position++;
                }
                else if (touche == sf::Keyboard::Left && position > 0) {
                    position--;
                }
                else if (touche == sf::Keyboard::Home) {
                    position = 0;
                }
                else if (touche == sf::Keyboard::End) {
                    position = generations.size() - 1;
                }
                else if (touche == sf::Keyboard::Space) {
                    lecture = !lecture;
                    horloge.restart();
                }
            }
        }
        if (lecture && horloge.getElapsedTime() >= delai()) {
            horloge.restart();
            if (position + 1 < generations.size()) {
                position++;
            }
            else {
                lecture = false;
            }
        }
        sf::sleep(sf::milliseconds(10));
    }
    hauteurBas = HAUTEUR_BARRE;
    grilleCourante = nullptr;
    if (!fenetre.isOpen()) {
        ferme = true;
    }
    return resultat;
}
