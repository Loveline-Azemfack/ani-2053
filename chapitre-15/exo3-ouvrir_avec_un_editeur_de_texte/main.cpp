#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string ligne;

    unsigned long long sommets = 0;
    unsigned long long uv = 0;
    unsigned long long normales = 0;
    unsigned long long faces = 0;
    unsigned long long triangles = 0;

    bool uvUtilisees = false;

    vector<string> objets;

    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        stringstream ss(ligne);
        string type;

        ss >> type;

        if (type == "v")
        {
            sommets++;
        }
        else if (type == "vt")
        {
            uv++;
        }
        else if (type == "vn")
        {
            normales++;
        }
        else if (type == "o")
        {
            string nom;

            if (ss >> nom)
            {
                objets.push_back(nom);
            }
        }
        else if (type == "f")
        {
            faces++;

            unsigned long long coins = 0;
            string coin;

            while (ss >> coin)
            {
                coins++;

                size_t premierSlash = coin.find('/');

                if (premierSlash != string::npos)
                {
                    size_t deuxiemeSlash =
                        coin.find('/', premierSlash + 1);

                    string numeroUV;

                    if (deuxiemeSlash == string::npos)
                    {
                        numeroUV = coin.substr(premierSlash + 1);
                    }
                    else
                    {
                        numeroUV = coin.substr(
                            premierSlash + 1,
                            deuxiemeSlash - premierSlash - 1
                        );
                    }

                    if (!numeroUV.empty())
                    {
                        uvUtilisees = true;
                    }
                }
            }

            if (coins >= 3)
            {
                triangles += coins - 2;
            }
        }
    }

    cout << "SOMMETS " << sommets << '\n';
    cout << "UV " << uv << '\n';
    cout << "NORMALES " << normales << '\n';
    cout << "FACES " << faces << '\n';
    cout << "TRIANGLES " << triangles << '\n';

    cout << "UV_UTILISEES "
         << (uvUtilisees ? "OUI" : "NON") << '\n';

    cout << "OBJETS " << objets.size();

    for (const string& nom : objets)
    {
        cout << " " << nom;
    }

    cout << '\n';

    return 0;
}