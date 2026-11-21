#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Entree {
    string nom;
    int valeur;
    int cout;
    string etiquette;
    string genre;
    string cible;
    int ordre;
    bool gardee;
    string raison;
    string caseClassement;
};

int prioriteEtiquette(const string& etiquette) {
    if (etiquette == "MESUREE") return 0;
    if (etiquette == "OBSERVEE") return 1;
    return 2;
}

int prioriteCase(const string& nomCase) {
    if (nomCase == "MAINTENANT") return 0;
    if (nomCase == "DECOUPER") return 1;
    if (nomCase == "EN_PASSANT") return 2;
    return 3;
}

string determinerCase(int valeur, int cout) {
    if (valeur >= 3 && cout < 3) return "MAINTENANT";
    if (valeur >= 3 && cout >= 3) return "DECOUPER";
    if (valeur < 3 && cout < 3) return "EN_PASSANT";
    return "ON_NE_LE_FAIT_PAS";
}

int main() {
    int n;
    cin >> n;

    vector<Entree> entrees;
    unordered_map<string, int> indices;

    for (int i = 0; i < n; i++) {
        Entree e;

        cin >> e.nom >> e.valeur >> e.cout
            >> e.etiquette >> e.genre;

        e.cible = "";

        if (e.genre == "SOCLE") {
            cin >> e.cible;
        }

        e.ordre = i;
        e.gardee = true;
        e.raison = "";
        e.caseClassement = "";

        if (e.genre == "REECRITURE") {
            e.gardee = false;
            e.raison = "reecriture";
        } else if (e.genre == "CHOIX") {
            e.gardee = false;
            e.raison = "choix";
        } else if (e.etiquette == "-") {
            e.gardee = false;
            e.raison = "sans_etiquette";
        }

        indices[e.nom] = i;
        entrees.push_back(e);
    }

    // Ajuster la valeur des SOCLE selon leur cible.
    for (Entree& e : entrees) {
        if (e.genre == "SOCLE" && e.gardee) {
            auto it = indices.find(e.cible);

            if (it != indices.end()) {
                const Entree& cible = entrees[it->second];

                if (cible.genre == "MANQUE" && cible.gardee) {
                    e.valeur = max(e.valeur, cible.valeur);
                }
            }
        }
    }

    // Déterminer la case de chaque entrée gardée.
    for (Entree& e : entrees) {
        if (e.gardee) {
            e.caseClassement = determinerCase(e.valeur, e.cout);
        }
    }

    // Rassembler les entrées gardées.
    vector<Entree> gardees;

    for (const Entree& e : entrees) {
        if (e.gardee) {
            gardees.push_back(e);
        }
    }

    // Trier selon les règles de l'énoncé.
    sort(gardees.begin(), gardees.end(),
         [](const Entree& a, const Entree& b) {
             int caseA = prioriteCase(a.caseClassement);
             int caseB = prioriteCase(b.caseClassement);

             if (caseA != caseB) {
                 return caseA < caseB;
             }

             int etiquetteA = prioriteEtiquette(a.etiquette);
             int etiquetteB = prioriteEtiquette(b.etiquette);

             if (etiquetteA != etiquetteB) {
                 return etiquetteA < etiquetteB;
             }

             if (a.valeur != b.valeur) {
                 return a.valeur > b.valeur;
             }

             if (a.cout != b.cout) {
                 return a.cout < b.cout;
             }

             return a.ordre < b.ordre;
         });

    // Afficher les entrées classées.
    bool refus = false;

    for (const Entree& e : gardees) {
        cout << e.caseClassement << " "
             << e.nom << " "
             << e.etiquette << '\n';

        if (e.caseClassement == "ON_NE_LE_FAIT_PAS") {
            refus = true;
        }
    }

    // Afficher les entrées écartées dans leur ordre initial.
    for (const Entree& e : entrees) {
        if (!e.gardee) {
            cout << "HORS_LISTE "
                 << e.nom << " "
                 << e.raison << '\n';
        }
    }

    // Afficher le verdict.
    cout << "VERDICT "
         << (refus ? "HONNETE" : "COMPLAISANT")
         << '\n';

    return 0;
}