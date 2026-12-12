#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
using namespace std;

int main() {
    vector<string> membres;
    vector<string> methodes;
    set<string> membresVus;
    map<string, bool> methodesPubliques;

    set<string> appelants;
    set<string> applications;

    bool moteurAppelant = false;
    long long corpsEvites = 0;

    string genre;

    while (cin >> genre) {
        if (genre == "MEMBRE") {
            string nom;
            cin >> nom;

            if (membresVus.insert(nom).second) {
                membres.push_back(nom);
            }
        }

        else if (genre == "METHODE") {
            string nom, acces;
            cin >> nom >> acces;

            if (methodesPubliques.find(nom) == methodesPubliques.end()) {
                methodes.push_back(nom);
                methodesPubliques[nom] = false;
            }

            if (acces == "PUBLIQUE") {
                methodesPubliques[nom] = true;
            }
        }

        else if (genre == "CORPS") {
            string nom;
            long long lignes;
            cin >> nom >> lignes;

            corpsEvites += lignes;
        }

        else if (genre == "APPEL") {
            string chemin;
            cin >> chemin;

            appelants.insert(chemin);

            if (chemin.find("Engine/") == 0 ||
                chemin.find("Kernel/") == 0) {
                moteurAppelant = true;
            } else {
                size_t debut = string("Applications/").size();
                size_t fin = chemin.find('/', debut);

                string application = chemin.substr(debut, fin - debut);
                applications.insert(application);
            }
        }
    }

    cout << "POSSEDE " << membres.size();

    for (const string& membre : membres) {
        cout << " " << membre;
    }

    cout << '\n';

    if (appelants.empty()) {
        cout << "APPELE_PAR PERSONNE\n";
    } else if (moteurAppelant) {
        cout << "APPELE_PAR MOTEUR\n";
    } else if (applications.size() == 1) {
        cout << "APPELE_PAR UNE_APPLICATION "
             << *applications.begin() << '\n';
    } else {
        cout << "APPELE_PAR APPLICATIONS "
             << applications.size() << '\n';
    }

    cout << "APPELANTS " << appelants.size() << '\n';

    int nombreMethodesPubliques = 0;

    for (const string& methode : methodes) {
        if (methodesPubliques[methode]) {
            nombreMethodesPubliques++;
        }
    }

    cout << "PROMET " << nombreMethodesPubliques;

    for (const string& methode : methodes) {
        if (methodesPubliques[methode]) {
            cout << " " << methode;
        }
    }

    cout << '\n';
    cout << "CORPS_EVITES " << corpsEvites << '\n';

    if (membres.size() <= 3) {
        cout << "VERDICT SIMPLE\n";
    } else {
        cout << "VERDICT RICHE\n";
    }

    return 0;
}