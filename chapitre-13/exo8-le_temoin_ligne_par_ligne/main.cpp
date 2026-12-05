#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

const int MAX_LIGNES = 1000;
const int MAX_DEPENDANCES = 1000;

struct Ligne {
    int numero;
    string auteur;
    int nombreDependances;
    int dependances[MAX_DEPENDANCES];
    string texte;
    bool gardee;
};

Ligne lignes[MAX_LIGNES];
int lignesDefaut[MAX_LIGNES];
int decisives[MAX_LIGNES];

int main() {
    int nombreLignesDefaut;
    string premiereLigne;

    if (!getline(cin, premiereLigne)) {
        return 0;
    }

    istringstream fluxDefaut(premiereLigne);

    string mot;
    fluxDefaut >> mot >> nombreLignesDefaut;

    if (mot != "DEFAUT" ||
        nombreLignesDefaut < 1 ||
        nombreLignesDefaut > MAX_LIGNES) {
        return 0;
    }

    for (int i = 0; i < nombreLignesDefaut; i++) {
        fluxDefaut >> lignesDefaut[i];
    }

    int n;

    if (!(cin >> n) || n < 1 || n > MAX_LIGNES) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        lignes[i].gardee = true;

        if (!(cin >> lignes[i].numero
                  >> lignes[i].auteur
                  >> lignes[i].nombreDependances)) {
            return 0;
        }

        if (lignes[i].nombreDependances < 0 ||
            lignes[i].nombreDependances > MAX_DEPENDANCES) {
            return 0;
        }

        for (int j = 0; j < lignes[i].nombreDependances; j++) {
            if (!(cin >> lignes[i].dependances[j])) {
                return 0;
            }
        }

        getline(cin, lignes[i].texte);

        if (!lignes[i].texte.empty() && lignes[i].texte[0] == ' ') {
            lignes[i].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;
    int nombreDecisives = 0;

    for (int i = n - 1; i >= 0; i--) {
        essais++;
        lignes[i].gardee = false;

        bool compile = true;

        for (int j = 0; j < n && compile; j++) {
            if (!lignes[j].gardee) {
                continue;
            }

            for (int k = 0; k < lignes[j].nombreDependances; k++) {
                int dependance = lignes[j].dependances[k];

                for (int p = 0; p < n; p++) {
                    if (lignes[p].numero == dependance &&
                        !lignes[p].gardee) {
                        compile = false;
                        break;
                    }
                }

                if (!compile) {
                    break;
                }
            }
        }

        if (!compile) {
            lignes[i].gardee = true;
            refus++;
            continue;
        }

        bool defautPresent = true;

        for (int j = 0; j < nombreLignesDefaut; j++) {
            bool trouvee = false;

            for (int k = 0; k < n; k++) {
                if (lignes[k].numero == lignesDefaut[j] &&
                    lignes[k].gardee) {
                    trouvee = true;
                    break;
                }
            }

            if (!trouvee) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            lignes[i].gardee = true;
            decisives[nombreDecisives++] = lignes[i].numero;
        }
    }

    sort(decisives, decisives + nombreDecisives);

    int nombreGardees = 0;

    for (int i = 0; i < n; i++) {
        if (lignes[i].gardee) {
            nombreGardees++;
            cout << lignes[i].numero << " " << lignes[i].texte << '\n';
        }
    }

    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    cout << "DECISIVES";

    for (int i = 0; i < nombreDecisives; i++) {
        cout << " " << decisives[i];
    }

    cout << '\n';

    int plusPetiteAPP = -1;

    for (int i = 0; i < nombreDecisives; i++) {
        for (int j = 0; j < n; j++) {
            if (lignes[j].numero == decisives[i] &&
                lignes[j].auteur == "APP") {
                if (plusPetiteAPP == -1 ||
                    decisives[i] < plusPetiteAPP) {
                    plusPetiteAPP = decisives[i];
                }
            }
        }
    }

    if (plusPetiteAPP != -1) {
        cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteAPP << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}