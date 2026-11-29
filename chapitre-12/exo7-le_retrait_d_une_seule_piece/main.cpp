#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

struct Patch
{
    string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
    int risque = 0;
    string verdict;
};

int main()
{
    vector<Patch> patches;
    Patch patch;

    string ligne;
    string fichier;
    string typeFichier;

    bool patchActif = false;
    bool fichierActif = false;
    bool blocActif = false;

    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        istringstream flux(ligne);
        string premierMot;
        flux >> premierMot;

        if (premierMot == "PATCH")
        {
            if (patchActif)
            {
                patch.risque = patch.contacts + patch.touchees;
                patch.verdict = (patch.touchees == 0)
                                    ? "AJOUT"
                                    : "MODIFICATION";
                patches.push_back(patch);
            }

            patch = Patch();
            flux >> patch.nom;

            patchActif = true;
            fichierActif = false;
            blocActif = false;
        }
        else if (premierMot == "FICHIER")
        {
            fichierActif = true;
            blocActif = false;

            flux >> fichier >> typeFichier;
        }
        else if (patchActif && fichierActif)
        {
            char operation = premierMot[0];

            if (operation == '+' || operation == '-')
            {
                ++patch.lignes;

                if (typeFichier == "EXISTANT")
                {
                    if (!blocActif)
                    {
                        ++patch.contacts;
                        blocActif = true;
                    }

                    if (operation == '-')
                    {
                        ++patch.touchees;
                    }
                }
            }
            else if (operation == '=')
            {
                blocActif = false;
            }
        }
    }

    // Enregistrer le dernier patch
    if (patchActif)
    {
        patch.risque = patch.contacts + patch.touchees;
        patch.verdict = (patch.touchees == 0)
                            ? "AJOUT"
                            : "MODIFICATION";

        patches.push_back(patch);
    }

    if (patches.empty())
    {
        cout << "AUCUN\n";
        return 0;
    }

    // Afficher les résultats de chaque patch
    for (const Patch& p : patches)
    {
        cout << p.nom
             << " LIGNES " << p.lignes
             << " CONTACTS " << p.contacts
             << " TOUCHEES " << p.touchees
             << " RISQUE " << p.risque
             << " VERDICT " << p.verdict
             << '\n';
    }

    // Recherche du patch le plus sûr et du plus court
    int indicePlusSur = 0;
    int indicePlusCourt = 0;

    for (int i = 1; i < static_cast<int>(patches.size()); ++i)
    {
        if (patches[i].risque < patches[indicePlusSur].risque)
        {
            indicePlusSur = i;
        }

        if (patches[i].lignes < patches[indicePlusCourt].lignes)
        {
            indicePlusCourt = i;
        }
    }

    cout << "LE_PLUS_SUR " << patches[indicePlusSur].nom << '\n';
    cout << "LE_PLUS_COURT " << patches[indicePlusCourt].nom << '\n';

    return 0;
}