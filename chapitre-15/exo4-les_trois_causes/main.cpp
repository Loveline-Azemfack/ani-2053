#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int format = 0;
    int exportateur = 0;
    int chargeur = 0;
    int inexplique = 0;
    int aVerifier = 0;

    int questionsTotal = 0;
    int chargeurHorsCause = 0;

    for (int i = 0; i < n; i++)
    {
        string propriete;
        string r1, r2, r3;

        cin >> propriete >> r1 >> r2 >> r3;

        string cause;
        string action;

        int questions = 0;

        if (r1 != "OUI")
        {
            questions = 1;

            if (r1 == "NON")
            {
                cause = "FORMAT";
                action = "CHANGER_DE_FORMAT";
                format++;
                chargeurHorsCause++;
            }
            else
            {
                cause = "A_VERIFIER";
                action = "LIRE_LA_NORME";
                aVerifier++;
            }
        }
        else if (r2 != "OUI")
        {
            questions = 2;

            if (r2 == "NON")
            {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                exportateur++;
                chargeurHorsCause++;
            }
            else
            {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                aVerifier++;
            }
        }
        else if (r3 != "OUI")
        {
            questions = 3;

            if (r3 == "NON")
            {
                cause = "CHARGEUR";
                action = "CORRIGER_LE_CHARGEUR";
                chargeur++;
            }
            else
            {
                cause = "A_VERIFIER";
                action = "LIRE_LE_CHARGEUR";
                aVerifier++;
            }
        }
        else
        {
            questions = 3;
            cause = "INEXPLIQUE";
            action = "CHERCHER_AILLEURS";
            inexplique++;
        }

        questionsTotal += questions;

        cout << propriete << " "
             << cause << " "
             << action << " "
             << questions << '\n';
    }

    cout << "FORMAT " << format << '\n';
    cout << "EXPORTATEUR " << exportateur << '\n';
    cout << "CHARGEUR " << chargeur << '\n';
    cout << "INEXPLIQUE " << inexplique << '\n';
    cout << "A_VERIFIER " << aVerifier << '\n';
    cout << "QUESTIONS " << questionsTotal << '\n';
    cout << "CHARGEUR_HORS_DE_CAUSE "
         << chargeurHorsCause << '\n';

    return 0;
}