#include <iostream>
#include <string>
#include <set>

using namespace std;

int main()
{
    unsigned long long elements;
    unsigned long long taille;

    cin >> elements >> taille;

    int m;
    cin >> m;

    unsigned long long totalInverse = 0;
    unsigned long long totalInstantane = 0;

    set<string> genres;

    int plusCheres = 0;

    for (int i = 0; i < m; i++)
    {
        string operation;
        cin >> operation;

        unsigned long long k = 0;

        if (operation != "REORDONNER")
        {
            cin >> k;
        }

        unsigned long long inverse = 0;

        if (operation == "DEPLACER")
        {
            inverse = 8ULL + 4ULL * k;
        }
        else if (operation == "TOURNER")
        {
            inverse = 4ULL + 4ULL * k;
        }
        else if (operation == "REORDONNER")
        {
            inverse = 8ULL;
        }
        else if (operation == "SUPPRIMER")
        {
            inverse = k * (taille + 4ULL);
        }
        else if (operation == "RANGER")
        {
            inverse = 12ULL * k;
        }
        else if (operation == "AJOUTER")
        {
            inverse = 4ULL * k;
        }

        unsigned long long instantane = elements * taille;

        string retenu;

        if (inverse < instantane)
        {
            retenu = "INVERSE";
        }
        else
        {
            retenu = "INSTANTANE";
            plusCheres++;
        }

        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU " << retenu << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;

        genres.insert(operation);

        if (operation == "SUPPRIMER")
        {
            elements -= k;
        }
        else if (operation == "AJOUTER")
        {
            elements += k;
        }
    }

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}