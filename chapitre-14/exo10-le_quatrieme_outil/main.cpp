#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Action
{
    int minute;
    string nom;
};

int main()
{
    vector<Action> actions;

    int minute;
    string nom;

    while (cin >> minute >> nom)
    {
        actions.push_back({minute, nom});

        if (nom == "FIN")
            break;
    }

    long long mesure = 0;
    long long carte = 0;
    long long liste = 0;
    long long proposition = 0;
    long long source = 0;
    long long sourceAvantCarte = 0;

    int premieresApparitions[4] = {-1, -1, -1, -1};
    int livrables = 0;

    int premiereCarte = -1;

    for (int i = 0; i < static_cast<int>(actions.size()); i++)
    {
        if (actions[i].nom == "CARTE")
        {
            premiereCarte = actions[i].minute;
            break;
        }
    }

    for (int i = 0; i + 1 < static_cast<int>(actions.size()); i++)
    {
        int duree = actions[i + 1].minute - actions[i].minute;
        string action = actions[i].nom;

        if (action == "MESURE")
        {
            mesure += duree;
            if (premieresApparitions[0] == -1)
                premieresApparitions[0] = i;
        }
        else if (action == "CARTE")
        {
            carte += duree;
            if (premieresApparitions[1] == -1)
                premieresApparitions[1] = i;
        }
        else if (action == "LISTE")
        {
            liste += duree;
            if (premieresApparitions[2] == -1)
                premieresApparitions[2] = i;
        }
        else if (action == "PROPOSITION")
        {
            proposition += duree;
            if (premieresApparitions[3] == -1)
                premieresApparitions[3] = i;
        }
        else if (action == "SOURCE")
        {
            source += duree;

            if (premiereCarte == -1 ||
                actions[i].minute < premiereCarte)
            {
                sourceAvantCarte += duree;
            }
        }
    }

    for (int i = 0; i < 4; i++)
    {
        if (premieresApparitions[i] != -1)
            livrables++;
    }

    bool ordreCorrect = true;
    int precedente = -1;

    for (int i = 0; i < 4; i++)
    {
        if (premieresApparitions[i] != -1)
        {
            if (premieresApparitions[i] < precedente)
                ordreCorrect = false;

            precedente = premieresApparitions[i];
        }
    }

    long long temps = 0;

    if (!actions.empty())
        temps = actions.back().minute - actions.front().minute;

    string verdict;

    if (livrables < 4)
        verdict = "INCOMPLET";
    else if (!ordreCorrect)
        verdict = "DESORDRE";
    else if (sourceAvantCarte > 0)
        verdict = "SOURCE_TROP_TOT";
    else if (temps > 120)
        verdict = "HORS_TEMPS";
    else
        verdict = "METHODE_TENUE";

    cout << "MESURE " << mesure << '\n';
    cout << "CARTE " << carte << '\n';
    cout << "LISTE " << liste << '\n';
    cout << "PROPOSITION " << proposition << '\n';
    cout << "SOURCE " << source << '\n';
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    cout << "LIVRABLES " << livrables << '\n';
    cout << "TEMPS " << temps << '\n';
    cout << "VERDICT " << verdict << '\n';

    return 0;
}