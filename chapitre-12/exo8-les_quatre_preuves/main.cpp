#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int avertissementsAvant, avertissementsApres;
    int totalTests, echecsTests;
    int hauteur, largeur;

    // Lecture des avertissements
    cin >> mot >> avertissementsAvant >> avertissementsApres;

    // Lecture des tests
    cin >> mot >> totalTests >> echecsTests;

    // Lecture des dimensions des captures
    cin >> mot >> hauteur >> largeur;

    vector<string> capturesAvant(hauteur);
    vector<string> capturesApres(hauteur);

    // Lecture de la capture avant
    for (int i = 0; i < hauteur; ++i)
    {
        cin >> capturesAvant[i];
    }

    // Lecture de la capture après
    for (int i = 0; i < hauteur; ++i)
    {
        cin >> capturesApres[i];
    }

    // Lecture de l'utilisation
    string usage;
    cin >> mot >> usage;

    bool casse = false;
    int preuveEchouee = 0;
    int coutTotal = 0;

    // Preuve 1 : compilation
    coutTotal += 30;

    if (avertissementsApres > avertissementsAvant)
    {
        cout << "1 COMPILATION ECHEC +"
             << avertissementsApres - avertissementsAvant << '\n';

        casse = true;
        preuveEchouee = 1;
    }
    else
    {
        cout << "1 COMPILATION OK\n";
    }

    // Preuve 2 : tests
    if (!casse)
    {
        coutTotal += 60;

        if (totalTests == 0)
        {
            cout << "2 TESTS ECHEC AUCUN_TEST\n";
            casse = true;
            preuveEchouee = 2;
        }
        else if (echecsTests > 0)
        {
            cout << "2 TESTS ECHEC " << echecsTests << '\n';
            casse = true;
            preuveEchouee = 2;
        }
        else
        {
            cout << "2 TESTS OK " << totalTests << '\n';
        }
    }
    else
    {
        cout << "2 TESTS NON_JOUEE\n";
    }

    // Preuve 3 : captures
    if (!casse)
    {
        coutTotal += 180;

        int differences = 0;
        int premiereLigne = 0;
        int premiereColonne = 0;

        for (int i = 0; i < hauteur; ++i)
        {
            for (int j = 0; j < largeur; ++j)
            {
                if (capturesAvant[i][j] != capturesApres[i][j])
                {
                    ++differences;

                    if (premiereLigne == 0)
                    {
                        premiereLigne = i + 1;
                        premiereColonne = j + 1;
                    }
                }
            }
        }

        if (differences > 0)
        {
            cout << "3 CAPTURES ECHEC "
                 << differences << " "
                 << premiereLigne << " "
                 << premiereColonne << '\n';

            casse = true;
            preuveEchouee = 3;
        }
        else
        {
            cout << "3 CAPTURES OK\n";
        }
    }
    else
    {
        cout << "3 CAPTURES NON_JOUEE\n";
    }

    // Preuve 4 : usage
    if (!casse)
    {
        coutTotal += 600;

        if (usage == "PLAINTE")
        {
            cout << "4 USAGE ECHEC\n";
            casse = true;
            preuveEchouee = 4;
        }
        else
        {
            cout << "4 USAGE OK\n";
        }
    }
    else
    {
        cout << "4 USAGE NON_JOUEE\n";
    }

    // Résultat final
    cout << "COUT " << coutTotal << '\n';

    if (casse)
    {
        cout << "VERDICT CASSE " << preuveEchouee << '\n';
    }
    else
    {
        cout << "VERDICT RIEN_CASSE\n";
    }

    return 0;
}