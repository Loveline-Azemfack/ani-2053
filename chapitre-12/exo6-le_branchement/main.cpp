#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

struct Evenement
{
    int seconde;
    string type;
};

int main()
{
    string ligne;
    string mode;
    int intervalle;
    string cheminDocument;

    // Lecture du mode
    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string mot;
        flux >> mot >> mode;
    }

    // Lecture de l'intervalle
    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string mot;
        flux >> mot >> intervalle;
    }

    // Lecture du document
    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string mot;
        flux >> mot >> cheminDocument;
    }

    string cheminCourant = cheminDocument;

    int changements = 0;
    int document = 0;
    int E = 0;

    bool etoile = false;
    bool change = false;

    vector<Evenement> evenements;

    // Lecture des événements
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;

        istringstream flux(ligne);

        Evenement evenement;
        flux >> evenement.seconde >> evenement.type;

        evenements.push_back(evenement);

        if (evenement.type == "FIN")
            break;
    }

    int index = 0;
    int derniereSeconde = evenements.back().seconde;

    // Simulation seconde par seconde
    for (int seconde = 0; seconde <= derniereSeconde; ++seconde)
    {
        // 1. Traiter les événements de la seconde courante
        while (index < static_cast<int>(evenements.size()) &&
               evenements[index].seconde == seconde)
        {
            const Evenement& evenement = evenements[index];

            if (evenement.type == "FIN")
            {
                cout << "FIN " << seconde << '\n';
                cout << "CHEMIN_COURANT " << cheminCourant << '\n';
                cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
                cout << "DOCUMENT " << document << " SUR "
                     << changements << '\n';
                cout << "HORS_DOCUMENT "
                     << changements - document << '\n';

                return 0;
            }

            if (evenement.type == "CHANGE")
            {
                ++changements;
                change = true;
                etoile = true;
            }
            else if (evenement.type == "CTRL_S")
            {
                cout << seconde << " MANUEL "
                     << cheminCourant << " "
                     << changements << '\n';

                if (cheminCourant == cheminDocument)
                {
                    document = changements;
                }

                etoile = false;
                change = false;
                E = 0;
            }

            ++index;
        }

        // 2. Le composant reçoit Tick(1) à partir de la seconde 1
        if (seconde >= 1)
        {
            ++E;

            // 3. Vérifier si un secours automatique est nécessaire
            if (change && E >= intervalle)
            {
                string cheminSecours = cheminCourant + ".auto";

                cout << seconde << " AUTO "
                     << cheminSecours << " "
                     << changements << '\n';

                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }

                change = false;
                E = 0;
            }
        }
    }

    return 0;
}