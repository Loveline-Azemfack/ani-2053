#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    map<string, int> dossiers;

    int racine = 0;
    int fichiers = 0;
    string chemin;

    while (cin >> chemin) {
        fichiers++;

        size_t position = chemin.find('/');

        if (position == string::npos) {
            racine++;
        } else {
            string dossier = chemin.substr(0, position);
            dossiers[dossier]++;
        }
    }

    for (const auto& element : dossiers) {
        cout << element.first << " " << element.second << '\n';
    }

    string deborde = "AUCUN";

    if (dossiers.size() >= 2) {
        string candidat;
        int maximum = 0;

        for (const auto& element : dossiers) {
            if (element.second > maximum) {
                maximum = element.second;
                candidat = element.first;
            }
        }

        bool estUnique = true;

        for (const auto& element : dossiers) {
            if (element.first != candidat && element.second == maximum) {
                estUnique = false;
            }
        }

        bool assezGros = maximum >= 6;
        bool troisFoisPlus = true;

        for (const auto& element : dossiers) {
            if (element.first != candidat &&
                maximum < 3 * element.second) {
                troisFoisPlus = false;
            }
        }

        if (estUnique && assezGros && troisFoisPlus) {
            deborde = candidat;
        }
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';
    cout << "DEBORDE " << deborde << '\n';

    return 0;
}