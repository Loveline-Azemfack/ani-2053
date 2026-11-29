#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mot;
    int intervalle;
    string document;

    cin >> mot >> intervalle >> mot >> document;

    int tempsEcoule = 0;
    int instant = 0;

    bool change = false;
    bool disqueOK = true;

    int sauvegardes = 0;
    int echecs = 0;

    string commande;

    while (cin >> commande)
    {
        if (commande == "TOUCH")
        {
            change = true;
        }
        else if (commande == "TICK")
        {
            int duree;
            cin >> duree;

            if (duree > 0)
            {
                tempsEcoule += duree;
                instant += duree;
            }

            if (change && tempsEcoule >= intervalle)
            {
                if (disqueOK)
                {
                    cout << instant << " SECOURS\n";
                    sauvegardes++;

                    change = false;
                    tempsEcoule = 0;
                }
                else
                {
                    cout << instant << " ECHEC\n";
                    echecs++;
                }
            }
        }
        else if (commande == "CTRL_S")
        {
            if (disqueOK)
            {
                cout << instant << " MANUELLE\n";
                sauvegardes++;

                change = false;
                tempsEcoule = 0;
            }
            else
            {
                cout << instant << " MANUELLE_ECHEC\n";
                echecs++;
            }
        }
        else if (commande == "DISQUE")
        {
            string etat;
            cin >> etat;

            disqueOK = (etat == "OK");
        }
    }

    cout << "SAUVEGARDES " << sauvegardes << '\n';
    cout << "ECHECS " << echecs << '\n';

    cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << '\n';

    string nomSecours;

    if (document == "-")
    {
        nomSecours = "planche-sans-nom.nkref.auto";
    }
    else
    {
        nomSecours = document + ".auto";
    }

    cout << "SECOURS_NOM " << nomSecours << '\n';

    return 0;
}