#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    vector<string> pileUtilisateur;
    vector<int> traitsOutil;

    int numeroTrait = 0;
    int operations = 0;
    int annulables = 0;

    int justes = 0;
    int riens = 0;
    int trahis = 0;

    string operation;

    while (cin >> operation)
    {
        if (operation == "ANNULE")
        {
            string attendu = "AUCUNE";

            if (!pileUtilisateur.empty())
            {
                attendu = pileUtilisateur.back();
                pileUtilisateur.pop_back();
            }

            string obtenu = "RIEN";

            if (!traitsOutil.empty())
            {
                int numero = traitsOutil.back();
                traitsOutil.pop_back();

                obtenu = "TRAIT " + to_string(numero);
            }

            string verdict;

            if (obtenu == attendu ||
                (attendu == "AUCUNE" && obtenu == "RIEN"))
            {
                verdict = "JUSTE";
                justes++;
            }
            else if (obtenu == "RIEN")
            {
                verdict = "RIEN";
                riens++;
            }
            else
            {
                verdict = "TRAHI";
                trahis++;
            }

            cout << "ANNULE " << justes + riens + trahis
                 << " ATTENDU " << attendu
                 << " OBTENU " << obtenu
                 << " " << verdict << "\n";
        }
        else if (operation == "TRAIT")
        {
            numeroTrait++;
            operations++;
            annulables++;

            pileUtilisateur.push_back(
                "TRAIT " + to_string(numeroTrait)
            );

            traitsOutil.push_back(numeroTrait);
        }
        else if (operation == "EFFACE")
        {
            operations++;
            pileUtilisateur.push_back("EFFACE");

            traitsOutil.clear();
        }
        else if (operation == "RANGE")
        {
            operations++;
            pileUtilisateur.push_back("RANGE");
        }
        else
        {
            string nom;
            cin >> nom;

            operations++;

            pileUtilisateur.push_back(operation + " " + nom);
        }
    }

    cout << "JUSTES " << justes << "\n";
    cout << "RIENS " << riens << "\n";
    cout << "TRAHIS " << trahis << "\n";
    cout << "ANNULABLES " << annulables
         << " SUR " << operations << "\n";

    return 0;
}