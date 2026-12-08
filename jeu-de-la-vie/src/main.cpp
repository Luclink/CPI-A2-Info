#include "Application.h"
#include "TestUnitaire.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int ITERATIONS_PAR_DEFAUT = 1200;


void afficherUsage(const string& programme) {
    cerr
        << "Usage : " << programme << " <fichier> [console|graphique] [nombre_iterations] [--torique]" << endl
        << "        " << programme << " --test" << endl
        << "Par defaut : mode graphique, " << ITERATIONS_PAR_DEFAUT << " iterations." << endl;
}


int main(int argc, char* argv[])
{
    if (argc == 2 && string(argv[1]) == "--test") {
        return TestUnitaire::lancerTous() ? 0 : 1;
    }
    vector<string> arguments;
    bool torique = false;
    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--torique") {
            torique = true;
        }
        else {
            arguments.push_back(argv[i]);
        }
    }
    if (arguments.empty() || arguments.size() > 3) {
        afficherUsage(argv[0]);
        return 1;
    }

    string chemin = arguments[0];
    string mode = (arguments.size() >= 2) ? arguments[1] : "graphique";
    int n = ITERATIONS_PAR_DEFAUT;
    if (arguments.size() == 3) {
        try {
            n = stoi(arguments[2]);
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
        Application application(chemin, mode, n, torique);
        application.executer();
    }
    catch (const exception& e) {
        cerr
            << "Erreur : " << e.what() << endl;
        return 1;
    }
    return 0;
}
