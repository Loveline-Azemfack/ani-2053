#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

struct Calcul
{
    string nom;
    int nombre;
};

int main()
{
    vector<Calcul> calculs;
    unordered_set<string> offres;

    int appels = 0;
    string ligne;

    while (cin >> ligne)
    {
        if (ligne == "OFFRE")
        {
            string nom;
            cin >> nom;
            offres.insert(nom);
        }
        else
        {
            string action, nom;
            cin >> action >> nom;

            if (action == "APPELLE")
            {
                appels++;
            }
            else if (action == "CALCULE")
            {
                bool trouve = false;

                for (Calcul& calcul : calculs)
                {
                    if (calcul.nom == nom)
                    {
                        calcul.nombre++;
                        trouve = true;
                        break;
                    }
                }

                if (!trouve)
                    calculs.push_back({nom, 1});
            }
        }
    }

    int manques = 0;
    int doublons = 0;
    string premierManque = "AUCUN";
    int maximum = 0;

    for (const Calcul& calcul : calculs)
    {
        if (offres.count(calcul.nom))
        {
            cout << calcul.nom << " DOUBLON "
                 << calcul.nombre << '\n';
            doublons++;
        }
        else
        {
            cout << calcul.nom << " MANQUE "
                 << calcul.nombre << '\n';
            manques++;

            if (calcul.nombre > maximum)
            {
                maximum = calcul.nombre;
                premierManque = calcul.nom;
            }
        }
    }

    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "PREMIER_MANQUE " << premierManque << '\n';

    return 0;
}