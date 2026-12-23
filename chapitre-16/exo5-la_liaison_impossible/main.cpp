#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <algorithm>
#include <functional>

using namespace std;

struct Prise {
    string type;
    bool entree;
};

struct Lien {
    string source;
    string sortie;
    string destination;
    string entree;
    bool fautif;
};

int main() {
    string politique;
    if (!(cin >> politique)) {
        return 0;
    }

    unordered_set<string> noeuds;
    unordered_map<string, Prise> prises;
    unordered_set<string> conversions;
    vector<string> ordreNoeuds;
    vector<Lien> liens;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        string commande, a, b, c, d;
        ss >> commande;

        if (commande == "NOEUD") {
            ss >> a;
            noeuds.insert(a);
            ordreNoeuds.push_back(a);
        } else if (commande == "ENTREE" || commande == "SORTIE") {
            ss >> a >> b >> c;
            prises[a + "|" + b] = {c, commande == "ENTREE"};
        } else if (commande == "CONVERSION") {
            ss >> a >> b;
            conversions.insert(a + "|" + b);
        } else if (commande == "LIER") {
            ss >> a >> b >> c >> d;

            string verdict;
            bool fautif = false;
            bool remplacer = false;

            if (!noeuds.count(a) || !noeuds.count(c)) {
                verdict = "REFUSE NOEUD_INCONNU";
            } else if (a == c) {
                verdict = "REFUSE MEME_NOEUD";
            } else {
                string cleSortie = a + "|" + b;
                string cleEntree = c + "|" + d;

                if (!prises.count(cleSortie) ||
                    !prises.count(cleEntree)) {

                    if ((prises.count(cleSortie) &&
                         prises[cleSortie].entree) ||
                        (prises.count(cleEntree) &&
                         !prises[cleEntree].entree)) {
                        verdict = "REFUSE SENS";
                    } else {
                        verdict = "REFUSE PRISE_INCONNUE";
                    }
                } else if (prises[cleSortie].entree ||
                           !prises[cleEntree].entree) {
                    verdict = "REFUSE SENS";
                } else {
                    string typeSortie = prises[cleSortie].type;
                    string typeEntree = prises[cleEntree].type;

                    bool compatible =
                        typeSortie == typeEntree ||
                        conversions.count(typeSortie + "|" + typeEntree);

                    fautif = !compatible;

                    if (fautif && politique == "EMPECHER") {
                        verdict = "REFUSE TYPE";
                    } else {
                        vector<vector<string>> graphe;
                        unordered_map<string, int> index;

                        for (const string& nom : ordreNoeuds) {
                            if (!index.count(nom)) {
                                index[nom] = static_cast<int>(index.size());
                            }
                        }

                        graphe.resize(index.size());

                        for (const Lien& l : liens) {
                            graphe[index[l.source]].push_back(l.destination);
                        }

                        function<bool(string)> atteint =
                            [&](string courant) {
                                if (courant == a) {
                                    return true;
                                }

                                static unordered_set<string> visites;
                                return false;
                            };

                        unordered_set<string> visites;

                        function<bool(string)> chemin =
                            [&](const string& courant) {
                                if (courant == a) {
                                    return true;
                                }

                                if (visites.count(courant)) {
                                    return false;
                                }

                                visites.insert(courant);

                                for (const Lien& l : liens) {
                                    if (l.source == courant &&
                                        chemin(l.destination)) {
                                        return true;
                                    }
                                }

                                return false;
                            };

                        if (chemin(c)) {
                            verdict = "REFUSE BOUCLE";
                        } else {
                            for (auto it = liens.begin();
                                 it != liens.end(); ++it) {
                                if (it->destination == c &&
                                    it->entree == d) {
                                    liens.erase(it);
                                    remplacer = true;
                                    break;
                                }
                            }

                            liens.push_back({a, b, c, d, fautif});

                            if (fautif && politique == "SIGNALER") {
                                verdict = "ROUGE";
                            } else {
                                verdict = "ACCEPTE";
                            }

                            if (remplacer) {
                                verdict += " REMPLACE";
                            }
                        }
                    }
                }
            }

            cout << "LIER " << a << " " << b << " "
                 << c << " " << d << " " << verdict << '\n';
        }
    }

    int fautifs = 0;

    for (const Lien& l : liens) {
        if (l.fautif) {
            ++fautifs;
        }
    }

    int signales = politique == "SIGNALER" ? fautifs : 0;

    cout << "LIENS " << liens.size() << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    vector<string> ordre;
    unordered_set<string> ecrits;

    bool changement = true;

    while (changement) {
        changement = false;

        for (const string& nom : ordreNoeuds) {
            if (ecrits.count(nom)) {
                continue;
            }

            bool pret = true;

            for (const Lien& l : liens) {
                if (l.destination == nom &&
                    !ecrits.count(l.source)) {
                    pret = false;
                    break;
                }
            }

            if (pret) {
                ecrits.insert(nom);
                ordre.push_back(nom);
                changement = true;
            }
        }
    }

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : ordre) {
            cout << " " << nom;
        }
    }

    cout << '\n';
    cout << "EXECUTION "
         << (fautifs > 0 ? "ECHEC" : "OK") << '\n';

    return 0;
}