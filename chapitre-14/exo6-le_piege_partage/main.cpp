#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
using namespace std;

struct Piege {
    string etiquette;
    set<string> applications;
    int commentaires = 0;
};

struct Correction {
    string endroit;
    int appelants;
};

int main() {
    int n;
    cin >> n;

    vector<Piege> pieges;
    map<string, int> positions;

    for (int i = 0; i < n; i++) {
        string application, lieu, etiquette;
        cin >> application >> lieu >> etiquette;

        if (positions.find(etiquette) == positions.end()) {
            positions[etiquette] = static_cast<int>(pieges.size());

            Piege nouveau;
            nouveau.etiquette = etiquette;
            pieges.push_back(nouveau);
        }

        int position = positions[etiquette];

        pieges[position].applications.insert(application);
        pieges[position].commentaires++;
    }

    int m;
    cin >> m;

    map<string, Correction> meilleuresCorrections;

    for (int i = 0; i < m; i++) {
        string etiquette, endroit;
        int appelants;

        cin >> etiquette >> endroit >> appelants;

        if (positions.find(etiquette) == positions.end()) {
            continue;
        }

        int position = positions[etiquette];

        if (pieges[position].applications.size() < 2) {
            continue;
        }

        if (meilleuresCorrections.find(etiquette) ==
            meilleuresCorrections.end()) {
            meilleuresCorrections[etiquette] = {endroit, appelants};
        } else if (appelants <
                   meilleuresCorrections[etiquette].appelants) {
            meilleuresCorrections[etiquette] = {endroit, appelants};
        }
    }

    int bibliotheque = 0;
    int locaux = 0;
    int commentairesEvites = 0;
    int casseTotal = 0;

    for (const Piege& piege : pieges) {
        int nombreApplications =
            static_cast<int>(piege.applications.size());

        if (nombreApplications >= 2) {
            bibliotheque++;
            commentairesEvites += piege.commentaires;

            cout << piege.etiquette << " BIBLIOTHEQUE "
                 << nombreApplications << " CORRIGER ";

            if (meilleuresCorrections.find(piege.etiquette) ==
                meilleuresCorrections.end()) {
                cout << "AUCUN\n";
            } else {
                const Correction& correction =
                    meilleuresCorrections[piege.etiquette];

                cout << correction.endroit
                     << " CASSE " << correction.appelants << '\n';

                casseTotal += correction.appelants;
            }
        } else {
            locaux++;

            cout << piege.etiquette << " LOCAL "
                 << nombreApplications << '\n';
        }
    }

    cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
    cout << "LOCAUX " << locaux << '\n';
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}