#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <sstream>

using namespace std;

struct Note {
    string heure;
    string genre;
    int secondes;
    int valeur;
    int cout;
    string nom;
    int position;
};

struct Correction {
    string nom;
    int valeur;
    int cout;
    int position;
};

int main() {
    vector<Note> notes;
    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        Note n;

        ss >> n.heure >> n.genre
           >> n.secondes >> n.valeur
           >> n.cout >> n.nom;

        n.position = static_cast<int>(notes.size());

        if (n.genre == "HESITATION" && n.secondes < 3) {
            continue;
        }

        notes.push_back(n);
    }

    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandons = 0;
    int annulations = 0;

    string premiereAnnulation = "AUCUNE";

    vector<string> plusGrave;
    vector<Correction> corrections;
    unordered_map<string, int> indices;

    for (const Note& n : notes) {
        if (n.genre == "HESITATION") {
            ++hesitations;
        } else if (n.genre == "QUESTION") {
            ++questions;
        } else if (n.genre == "CONTOURNEMENT") {
            ++contournements;
        } else if (n.genre == "NON_ESSAYE") {
            ++nonEssayes;
        } else if (n.genre == "ABANDON") {
            ++abandons;
            plusGrave.push_back(n.nom);
        } else if (n.genre == "ANNULATION") {
            ++annulations;

            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = n.heure;
            }
        }

        if (!indices.count(n.nom)) {
            indices[n.nom] = static_cast<int>(corrections.size());

            corrections.push_back({
                n.nom,
                n.valeur,
                n.cout,
                n.position
            });
        } else {
            Correction& c = corrections[indices[n.nom]];

            c.valeur = max(c.valeur, n.valeur);
            c.cout = n.cout;
        }
    }

    vector<Correction> jourMeme;
    vector<Correction> ensuite;

    for (const Correction& c : corrections) {
        if (c.cout <= 5) {
            jourMeme.push_back(c);
        } else {
            ensuite.push_back(c);
        }
    }

    sort(ensuite.begin(), ensuite.end(),
         [](const Correction& a, const Correction& b) {
             if (a.valeur != b.valeur) {
                 return a.valeur > b.valeur;
             }

             if (a.cout != b.cout) {
                 return a.cout < b.cout;
             }

             return a.position < b.position;
         });

    cout << "NOTES " << notes.size() << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandons << '\n';
    cout << "ANNULATIONS " << annulations << '\n';

    cout << "PREMIERE_ANNULATION "
         << premiereAnnulation << '\n';

    cout << "LE_PLUS_GRAVE";

    if (plusGrave.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : plusGrave) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "JOUR_MEME";

    if (jourMeme.empty()) {
        cout << " AUCUN";
    } else {
        for (const Correction& c : jourMeme) {
            cout << " " << c.nom;
        }
    }

    cout << '\n';

    cout << "ENSUITE";

    if (ensuite.empty()) {
        cout << " AUCUN";
    } else {
        for (const Correction& c : ensuite) {
            cout << " " << c.nom;
        }
    }

    cout << '\n';

    return 0;
}