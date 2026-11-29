#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Composant
{
    string nom;
    string lieu;
    string touche;
    string filet;
};

int main()
{
    // Pourquoi lisons-nous les parties intouchables ?
    // Parce que nous devons éviter de modifier certaines parties de l'outil.
    string mot;
    int k;

    cin >> mot >> k;

    vector<string> intouchables;

    for (int i = 0; i < k; i++)
    {
        string partie;
        cin >> partie;
        intouchables.push_back(partie);
    }

    // Pourquoi lisons-nous le nombre de composants ?
    // Parce que nous devons traiter exactement les composants fournis.
    int n;
    cin >> n;

    vector<Composant> composants;

    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;

    vector<string> prets;

    for (int i = 0; i < n; i++)
    {
        Composant composant;

        int b;
        cin >> composant.nom >> b;

        // Pourquoi enregistrons-nous les besoins ?
        // Parce que les besoins déterminent l'endroit où le composant doit vivre.
        vector<string> besoins;

        for (int j = 0; j < b; j++)
        {
            string besoin;
            cin >> besoin;
            besoins.push_back(besoin);
        }

        int t;
        cin >> t;

        // Pourquoi enregistrons-nous les parties modifiées ?
        // Parce que seules ces parties permettent de savoir ce qu'il ne faut pas toucher.
        vector<string> partiesModifiees;

        for (int j = 0; j < t; j++)
        {
            string partie;
            cin >> partie;
            partiesModifiees.push_back(partie);
        }

        int e;
        cin >> e;

        // QUESTION 1 : Où cela vit-il ?

        bool utiliseGlue = false;
        bool utiliseDisqueOuHorlogeOuReseau = false;

        for (const string& besoin : besoins)
        {
            if (besoin == "FENETRE" ||
                besoin == "SOURIS" ||
                besoin == "CLAVIER" ||
                besoin == "GPU")
            {
                utiliseGlue = true;
            }

            if (besoin == "DISQUE" ||
                besoin == "HORLOGE" ||
                besoin == "RESEAU")
            {
                utiliseDisqueOuHorlogeOuReseau = true;
            }
        }

        // Pourquoi vérifions-nous GLUE en premier ?
        // Parce que cette règle est prioritaire sur celle de DECOUPER.
        if (utiliseGlue)
        {
            composant.lieu = "GLUE";
        }
        else if (utiliseDisqueOuHorlogeOuReseau)
        {
            composant.lieu = "DECOUPER";
        }
        else
        {
            composant.lieu = "FICHIER_PUR";
        }

        // QUESTION 2 : Qu'est-ce que je ne dois pas toucher ?

        composant.touche = "INTACT";

        for (const string& partie : partiesModifiees)
        {
            if (find(intouchables.begin(),
                     intouchables.end(),
                     partie) != intouchables.end())
            {
                composant.touche = "REVOIR " + partie;
                break;
            }
        }

        // QUESTION 3 : Comment saurai-je que je n'ai rien cassé ?

        if (e == 0)
        {
            composant.filet = "FILET_D_ABORD";
            filetsAPoser++;
        }
        else
        {
            composant.filet = "FILET_EXISTANT";
        }

        // Comptabilisation des résultats.

        if (composant.lieu == "FICHIER_PUR")
        {
            purs++;
        }

        if (composant.touche != "INTACT")
        {
            aRevoir++;
        }

        if (composant.touche == "INTACT" &&
            composant.filet == "FILET_EXISTANT")
        {
            prets.push_back(composant.nom);
        }

        composants.push_back(composant);
    }

    // Affichage des résultats de chaque composant.

    for (const Composant& composant : composants)
    {
        cout << composant.nom << " "
             << composant.lieu << " "
             << composant.touche << " "
             << composant.filet << '\n';
    }

    // Affichage du bilan.

    cout << "PURS " << purs << '\n';
    cout << "A_REVOIR " << aRevoir << '\n';
    cout << "FILETS_A_POSER " << filetsAPoser << '\n';

    cout << "PRETS";

    if (prets.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : prets)
        {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}