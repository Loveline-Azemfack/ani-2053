#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include <algorithm>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
    vector<int> inclus;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_map<string, int> indices;

    vector<string> lieux;
    unordered_map<string, long long> totalLieu;

    long long total = 0;

    for (int i = 0; i < n; ++i) {
        cin >> fichiers[i].nom >> fichiers[i].lieu >> fichiers[i].lignes;
        indices[fichiers[i].nom] = i;
        total += fichiers[i].lignes;

        if (!totalLieu.count(fichiers[i].lieu)) {
            lieux.push_back(fichiers[i].lieu);
        }

        totalLieu[fichiers[i].lieu] += fichiers[i].lignes;
    }

    int m;
    cin >> m;

    vector<bool> estInclus(n, false);

    for (int i = 0; i < m; ++i) {
        string a, b;
        cin >> a >> b;

        int ia = indices[a];
        int ib = indices[b];

        fichiers[ia].inclus.push_back(ib);
        estInclus[ib] = true;
    }

    vector<int> entrees;
    long long entreesTotal = 0;

    for (int i = 0; i < n; ++i) {
        if (!estInclus[i]) {
            entrees.push_back(i);
            entreesTotal += fichiers[i].lignes;
        }
    }

    long long meilleurAvec = -1;
    string commencerPar = "AUCUN";
    long long meilleurePart = 0;

    for (int indice : entrees) {
        unordered_set<int> visites;

        function<long long(int)> parcourir = [&](int courant) {
            if (visites.count(courant)) {
                return 0LL;
            }

            visites.insert(courant);

            long long somme = fichiers[courant].lignes;

            for (int suivant : fichiers[courant].inclus) {
                somme += parcourir(suivant);
            }

            return somme;
        };

        long long avec = parcourir(indice);

        cout << fichiers[indice].nom
             << " SEUL " << fichiers[indice].lignes
             << " AVEC " << avec << '\n';

        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            commencerPar = fichiers[indice].nom;
            meilleurePart = total == 0 ? 0 : (100 * avec) / total;
        }
    }

    for (const string& lieu : lieux) {
        cout << "LIEU " << lieu << " " << totalLieu[lieu] << '\n';
    }

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entreesTotal << '\n';
    cout << "CACHEES " << total - entreesTotal << '\n';
    cout << "COMMENCER_PAR " << commencerPar << '\n';
    cout << "PART " << meilleurePart << '\n';

    return 0;
}