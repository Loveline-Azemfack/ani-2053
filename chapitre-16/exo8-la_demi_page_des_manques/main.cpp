#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>

using namespace std;

string minuscule(string mot) {
    for (char& c : mot) {
        unsigned char u = static_cast<unsigned char>(c);

        if (u >= 'A' && u <= 'Z') {
            c = static_cast<char>(u - 'A' + 'a');
        }
    }

    return mot;
}

bool lettreOuChiffre(unsigned char c) {
    return isalnum(c) || c >= 128;
}

int main() {
    unordered_set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    unordered_set<string> promesses = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    unordered_set<string> jargon = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler",
        "pointeur", "mémoire", "bibliothèque", "shader"
    };

    string ligne;
    int nombreLignes = 0;
    int totalExcuses = 0;
    int totalPromesses = 0;
    int totalJargon = 0;

    while (getline(cin, ligne)) {
        if (ligne.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }

        ++nombreLignes;

        bool aExcuse = false;
        bool aPromesse = false;
        bool aJargon = false;

        string mot;

        auto verifierMot = [&]() {
            if (mot.empty()) {
                return;
            }

            string normalise = minuscule(mot);

            if (excuses.count(normalise)) {
                aExcuse = true;
            }

            if (promesses.count(normalise)) {
                aPromesse = true;
            }

            if (jargon.count(normalise)) {
                aJargon = true;
            }

            if (normalise.size() == 4 &&
                normalise[0] == '2' &&
                normalise[1] == '0' &&
                isdigit(static_cast<unsigned char>(normalise[2])) &&
                isdigit(static_cast<unsigned char>(normalise[3]))) {
                aPromesse = true;
            }

            mot.clear();
        };

        for (unsigned char c : ligne) {
            if (lettreOuChiffre(c)) {
                mot += static_cast<char>(c);
            } else {
                verifierMot();
            }
        }

        verifierMot();

        cout << nombreLignes;

        if (!aExcuse && !aPromesse && !aJargon) {
            cout << " OK";
        } else {
            if (aExcuse) {
                cout << " EXCUSE";
                ++totalExcuses;
            }

            if (aPromesse) {
                cout << " PROMESSE";
                ++totalPromesses;
            }

            if (aJargon) {
                cout << " JARGON";
                ++totalJargon;
            }
        }

        cout << '\n';
    }

    cout << "LIGNES " << nombreLignes << '\n';
    cout << "EXCUSES " << totalExcuses << '\n';
    cout << "PROMESSES " << totalPromesses << '\n';
    cout << "JARGONS " << totalJargon << '\n';

    cout << "LONGUEUR "
         << (nombreLignes > 20 ? "TROP_LONG" : "OK")
         << '\n';

    string verdict;

    if (nombreLignes == 0) {
        verdict = "VIDE";
    } else if (totalExcuses == 0 &&
               totalPromesses == 0 &&
               totalJargon == 0 &&
               nombreLignes <= 20) {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }

    cout << "VERDICT " << verdict << '\n';

    return 0;
}