#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

int main()
{
    int n, c, a;

    string mot;
    cin >> mot >> n;

    vector<string> avant(n);

    for (int i = 0; i < n; i++)
    {
        cin >> avant[i];
    }

    cin >> mot >> c;

    unordered_set<string> corrige;

    for (int i = 0; i < c; i++)
    {
        string cle;
        cin >> cle;
        corrige.insert(cle);
    }

    cin >> mot >> a;

    unordered_set<string> apres;
    vector<string> listeApres;

    for (int i = 0; i < a; i++)
    {
        string cle;
        cin >> cle;
        apres.insert(cle);
        listeApres.push_back(cle);
    }

    int vraies = 0;
    int fausses = 0;
    int oubliees = 0;
    int nouvelles = 0;

    for (const string& cle : listeApres)
    {
        bool existeDansAvant = false;

        for (const string& ancienne : avant)
        {
            if (cle == ancienne)
            {
                existeDansAvant = true;
                break;
            }
        }

        if (!existeDansAvant)
        {
            nouvelles++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        const string& cle = avant[i];

        if (corrige.find(cle) != corrige.end())
        {
            cout << i + 1 << " " << cle << " DEVENUE_FAUSSE" << endl;
            fausses++;
        }
        else if (apres.find(cle) != apres.end())
        {
            cout << i + 1 << " " << cle << " ENCORE_VRAIE" << endl;
            vraies++;
        }
        else
        {
            cout << i + 1 << " " << cle << " OUBLIEE" << endl;
            oubliees++;
        }
    }

    int partOubliee = 0;

    if (vraies + oubliees != 0)
    {
        partOubliee = (100 * oubliees) / (vraies + oubliees);
    }

    cout << "VRAIES " << vraies << endl;
    cout << "FAUSSES " << fausses << endl;
    cout << "OUBLIEES " << oubliees << endl;
    cout << "NOUVELLES " << nouvelles << endl;
    cout << "PART_OUBLIEE " << partOubliee << endl;

    return 0;
}