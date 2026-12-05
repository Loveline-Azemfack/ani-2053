#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int c1, c2, c3, c4;
    cin >> ws;

    string etiquette;
    cin >> etiquette >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    vector<string> plusUneHeure;

    for (int i = 0; i < n; i++)
    {
        string nom;
        string arrive, lu, ailleurs, temoin;

        cin >> nom;
        cin >> etiquette >> arrive;
        cin >> etiquette >> lu;
        cin >> etiquette >> ailleurs;
        cin >> etiquette >> temoin;

        string etage;
        int questions;
        int minutes;

        if (arrive == "NON")
        {
            etage = "CHEZ_VOUS";
            questions = 1;
            minutes = c1;
        }
        else if (lu == "NON")
        {
            etage = "EN_DESSOUS";
            questions = 2;
            minutes = c1 + c2;
        }
        else if (ailleurs == "ECHOUE")
        {
            etage = "EN_DESSOUS";
            questions = 3;
            minutes = c1 + c2 + c3;
        }
        else
        {
            questions = 4;
            minutes = c1 + c2 + c3 + c4;

            if (temoin == "REPRODUIT")
            {
                etage = "EN_DESSOUS";
            }
            else
            {
                etage = "CHEZ_VOUS";
            }
        }

        cout << nom << " " << etage << " "
             << questions << " " << minutes << "\n";

        if (etage == "CHEZ_VOUS")
        {
            chezVous++;
        }
        else
        {
            enDessous++;
        }

        totalMinutes += minutes;

        if (minutes > 60)
        {
            plusUneHeure.push_back(nom);
        }
    }

    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << totalMinutes << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : plusUneHeure)
        {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}