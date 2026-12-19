#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    unsigned long long taille;
    unsigned long long profondeur;
    unsigned long long budget;

    cin >> taille >> profondeur >> budget;

    unsigned long long parElement = taille * profondeur;

    unsigned long long nombrePlanches = 0;

    unsigned long long nombreElements;

    while (cin >> nombreElements)
    {
        unsigned long long coutTotal =
            nombreElements * parElement;

        unsigned long long centiemes =
            (coutTotal * 100ULL + 524288ULL) / 1048576ULL;

        unsigned long long partieEntiere = centiemes / 100;
        unsigned long long partieDecimale = centiemes % 100;

        cout << nombreElements
             << " COUT " << coutTotal
             << " MIO "
             << partieEntiere << '.'
             << setfill('0') << setw(2)
             << partieDecimale << setfill(' ')
             << " VERDICT ";

        if (coutTotal <= budget)
        {
            cout << "INSTANTANE";
        }
        else
        {
            cout << "INVERSE";
        }

        cout << '\n';

        nombrePlanches++;
    }

    unsigned long long seuil = budget / parElement;

    cout << "PLANCHES " << nombrePlanches << '\n';
    cout << "PAR_ELEMENT " << parElement << '\n';
    cout << "SEUIL " << seuil << '\n';

    return 0;
}