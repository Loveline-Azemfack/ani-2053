#include <iostream>
#include <string>
#include <set>

using namespace std;

int main()
{
    int n;
    cin >> n;

    int fichiers = 0;
    int lignes = 0;
    int regles = 0;
    int glue = 0;

    set<string> dossiers;

    for (int i = 0; i < n; i++)
    {
        string chemin;
        string genre;
        int nbLignes;

        cin >> chemin >> nbLignes >> genre;

        if (genre == "PROJET")
        {
            continue;
        }

        fichiers++;
        lignes += nbLignes;

        if (genre == "REGLES")
        {
            regles += nbLignes;
        }
        else if (genre == "GLUE")
        {
            glue += nbLignes;
        }

        size_t position = chemin.find_last_of('/');

        if (position == string::npos)
        {
            dossiers.insert(".");
        }
        else
        {
            dossiers.insert(chemin.substr(0, position));
        }
    }

    string rapport;

    if (regles == 0 && glue == 0)
    {
        rapport = "AUCUN";
    }
    else if (regles == 0)
    {
        rapport = "SANS_REGLES";
    }
    else if (glue == 0)
    {
        rapport = "SANS_GLUE";
    }
    else if (glue >= regles)
    {
        int k = (2 * glue + regles) / (2 * regles);
        rapport = "1:" + to_string(k);
    }
    else
    {
        int k = (2 * regles + glue) / (2 * glue);
        rapport = to_string(k) + ":1";
    }

    string lecture;

    if (fichiers == 0)
    {
        lecture = "AUCUNE";
    }
    else if (dossiers.size() >= 2)
    {
        lecture = "PAR_DOSSIERS";
    }
    else
    {
        lecture = "BOUT_EN_BOUT";
    }

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << lignes << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';
    cout << "RAPPORT " << rapport << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "LECTURE " << lecture << '\n';

    return 0;
}