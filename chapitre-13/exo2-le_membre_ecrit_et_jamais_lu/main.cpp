#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Membre
{
    string nom;
    bool ecrit = false;
    bool lu = false;
    string premierLieu;
    vector<string> getters;
};

struct Appel
{
    string nom;
};

int main()
{
    vector<Membre> membres;
    vector<Appel> appels;

    string ligne;
    int ignores = 0;

    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        size_t position = ligne.find(' ');
        if (position == string::npos)
        {
            continue;
        }

        string lieu = ligne.substr(0, position);
        string contenu = ligne.substr(position + 1);

        if (contenu.rfind("COMMENTE", 0) == 0)
        {
            ignores++;
            continue;
        }

        string genre;
        string nom;
        string nom2;

        if (contenu.rfind("DECL ", 0) == 0)
        {
            genre = "DECL";
            nom = contenu.substr(5);

            bool existe = false;

            for (const Membre& membre : membres)
            {
                if (membre.nom == nom)
                {
                    existe = true;
                    break;
                }
            }

            if (!existe)
            {
                Membre nouveau;
                nouveau.nom = nom;
                membres.push_back(nouveau);
            }
        }
        else if (contenu.rfind("ECRIT ", 0) == 0)
        {
            nom = contenu.substr(6);

            for (Membre& membre : membres)
            {
                if (membre.nom == nom)
                {
                    if (!membre.ecrit)
                    {
                        membre.premierLieu = lieu;
                    }

                    membre.ecrit = true;
                    break;
                }
            }
        }
        else if (contenu.rfind("LU ", 0) == 0)
        {
            nom = contenu.substr(3);

            for (Membre& membre : membres)
            {
                if (membre.nom == nom)
                {
                    membre.lu = true;
                    break;
                }
            }
        }
        else if (contenu.rfind("GETTER ", 0) == 0)
        {
            size_t espace = contenu.find(' ', 7);

            if (espace != string::npos)
            {
                nom = contenu.substr(7, espace - 7);
                nom2 = contenu.substr(espace + 1);

                for (Membre& membre : membres)
                {
                    if (membre.nom == nom2)
                    {
                        membre.getters.push_back(nom);
                        break;
                    }
                }
            }
        }
        else if (contenu.rfind("APPEL ", 0) == 0)
        {
            nom = contenu.substr(6);
            appels.push_back({nom});
        }
    }

    int morts = 0;

    for (const Membre& membre : membres)
    {
        bool getterAppelee = false;

        for (const string& getter : membre.getters)
        {
            for (const Appel& appel : appels)
            {
                if (getter == appel.nom)
                {
                    getterAppelee = true;
                    break;
                }
            }

            if (getterAppelee)
            {
                break;
            }
        }

        if (!membre.ecrit)
        {
            cout << membre.nom << " JAMAIS_ECRIT\n";
        }
        else if (membre.lu || getterAppelee)
        {
            cout << membre.nom << " VIVANT\n";
        }
        else
        {
            cout << membre.nom << " MORT " << membre.premierLieu << "\n";
            morts++;
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}