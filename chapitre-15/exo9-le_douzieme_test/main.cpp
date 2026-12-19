#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    size_t profondeur;
    long long valeur;

    cin >> profondeur >> valeur;

    vector<long long> passe;
    vector<long long> futur;

    long long dernierGeste = 0;

    unsigned long long empiles = 0;
    unsigned long long fusionnes = 0;
    unsigned long long oublies = 0;

    string commande;

    while (cin >> commande)
    {
        if (commande == "AVANT")
        {
            long long geste;
            cin >> geste;

            if (geste != 0 &&
                geste == dernierGeste &&
                !passe.empty())
            {
                fusionnes++;
            }
            else
            {
                dernierGeste = geste;

                passe.push_back(valeur);
                empiles++;

                futur.clear();

                if (passe.size() > profondeur)
                {
                    passe.erase(passe.begin());
                    oublies++;
                }
            }
        }
        else if (commande == "POSER")
        {
            cin >> valeur;
        }
        else if (commande == "FIN")
        {
            dernierGeste = 0;
        }
        else if (commande == "ANNULER")
        {
            if (passe.empty())
            {
                cout << "ANNULER RIEN\n";
            }
            else
            {
                futur.push_back(valeur);

                valeur = passe.back();
                passe.pop_back();

                dernierGeste = 0;

                cout << "ANNULER " << valeur << '\n';
            }
        }
        else if (commande == "REFAIRE")
        {
            if (futur.empty())
            {
                cout << "REFAIRE RIEN\n";
            }
            else
            {
                passe.push_back(valeur);

                valeur = futur.back();
                futur.pop_back();

                dernierGeste = 0;

                cout << "REFAIRE " << valeur << '\n';
            }
        }
        else if (commande == "VIDER")
        {
            passe.clear();
            futur.clear();

            dernierGeste = 0;
        }
    }

    cout << "VALEUR " << valeur << '\n';
    cout << "PASSES " << passe.size() << '\n';
    cout << "FUTURS " << futur.size() << '\n';
    cout << "EMPILES " << empiles << '\n';
    cout << "FUSIONNES " << fusionnes << '\n';
    cout << "OUBLIES " << oublies << '\n';

    return 0;
}