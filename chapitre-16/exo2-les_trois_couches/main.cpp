#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Operation {
    string type;
    string a;
    string b;
};

int main() {
    vector<Operation> operations;
    unordered_map<string, int> couches;
    vector<string> ordreComposants;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        string commande, a, b;

        ss >> commande >> a;

        if (commande == "COMPOSANT") {
            int couche;
            ss >> couche;

            if (!couches.count(a)) {
                ordreComposants.push_back(a);
            }

            couches[a] = couche;
        } else if (commande == "UTILISE" || commande == "TESTE") {
            ss >> b;
            operations.push_back({commande, a, b});
        }
    }

    int compteCouches[4] = {0, 0, 0, 0};

    for (const auto& nom : ordreComposants) {
        ++compteCouches[couches[nom]];
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaVu;

    for (const auto& op : operations) {
        string verdict = "OK";

        if (op.type == "UTILISE") {
            if (!couches.count(op.a) || !couches.count(op.b)) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (couches[op.a] < couches[op.b]) {
                verdict = "MONTEE";
                ++montees;

                if (!dejaVu.count(op.a)) {
                    aRevoir.push_back(op.a);
                    dejaVu.insert(op.a);
                }
            }

            cout << "UTILISE " << op.a << " " << op.b
                 << " " << verdict << '\n';
        } else {
            if (!couches.count(op.a)) {
                verdict = "INCONNU";
                ++inconnus;
            } else if (couches[op.a] == 1 || couches[op.a] == 2) {
                verdict = "GARDE_FOU";
                ++gardeFou;

                if (!dejaVu.count(op.a)) {
                    aRevoir.push_back(op.a);
                    dejaVu.insert(op.a);
                }
            }

            cout << "TESTE " << op.a << " " << op.b
                 << " " << verdict << '\n';
        }
    }

    cout << "COUCHE1 " << compteCouches[1] << '\n';
    cout << "COUCHE2 " << compteCouches[2] << '\n';
    cout << "COUCHE3 " << compteCouches[3] << '\n';
    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (aRevoir.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : aRevoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}