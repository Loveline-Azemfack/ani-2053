#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    vector<Besoin> besoins;
    unordered_set<string> livres;
    vector<string> actions;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        string commande;
        ss >> commande;

        if (commande == "BESOIN") {
            Besoin b;
            ss >> b.nom >> b.moment;
            besoins.push_back(b);
        } else if (commande == "LIVRE") {
            string nom;
            ss >> nom;
            livres.insert(nom);
        } else if (commande == "SEANCE") {
            string action;

            while (ss >> action) {
                actions.push_back(action);
            }
        }
    }

    unordered_set<string> actionsConnues;

    for (const string& action : actions) {
        actionsConnues.insert(action);
    }

    vector<string> risques;
    unordered_set<string> risquesVus;

    for (const Besoin& b : besoins) {
        if (b.moment != "LANCEMENT" &&
            !actionsConnues.count(b.moment) &&
            !livres.count(b.nom) &&
            !risquesVus.count(b.nom)) {

            risques.push_back(b.nom);
            risquesVus.insert(b.nom);
        }
    }

    int essais = 0;
    int ajoutes = 0;

    while (true) {
        ++essais;

        vector<string> moments;
        moments.push_back("LANCEMENT");

        for (const string& action : actions) {
            moments.push_back(action);
        }

        bool manqueTrouve = false;

        for (const string& moment : moments) {
            for (const Besoin& b : besoins) {
                if (b.moment == moment &&
                    !livres.count(b.nom)) {

                    cout << "ESSAI " << essais << " "
                         << moment << " MANQUE "
                         << b.nom << '\n';

                    livres.insert(b.nom);
                    ++ajoutes;
                    manqueTrouve = true;
                    break;
                }
            }

            if (manqueTrouve) {
                break;
            }
        }

        if (!manqueTrouve) {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutes << '\n';

    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : risques) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}