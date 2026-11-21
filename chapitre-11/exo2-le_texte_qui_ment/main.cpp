#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <unordered_map>

using namespace std;

struct Annonce
{
    string hash;
    string etat;
    string fonction;
};

int main()
{
    int H;
    cin >> H;

    vector<string> hashes(H);
    vector<unordered_set<string>> etats(H);

    unordered_map<string, int> indices;
    unordered_set<string> fonctions;

    for (int i = 0; i < H; i++)
    {
        string hash, action;
        int k;

        cin >> hash >> action >> k;

        hashes[i] = hash;
        indices[hash] = i;

        for (int j = 0; j < k; j++)
        {
            string fonction;
            cin >> fonction;

            if (action == "AJOUTE")
            {
                fonctions.insert(fonction);
            }
            else if (action == "RETIRE")
            {
                fonctions.erase(fonction);
            }
        }

        etats[i] = fonctions;
    }

    int A;
    cin >> A;

    vector<Annonce> annonces(A);

    for (int i = 0; i < A; i++)
    {
        cin >> annonces[i].hash
            >> annonces[i].etat
            >> annonces[i].fonction;
    }

    int mensonges = 0;

    for (int i = 0; i < A; i++)
    {
        const Annonce& annonce = annonces[i];

        int debut = indices[annonce.hash];

        auto estFausse = [&](int commit)
        {
            bool presente =
                etats[commit].find(annonce.fonction)
                != etats[commit].end();

            if (annonce.etat == "A_VENIR")
            {
                return presente;
            }

            return !presente;
        };

        int dernier = H - 1;

        if (!estFausse(dernier))
        {
            cout << "ANNONCE " << i + 1 << " VRAI\n";
        }
        else
        {
            int depuis = dernier;

            for (int j = dernier; j >= debut; j--)
            {
                if (estFausse(j))
                {
                    depuis = j;
                }
                else
                {
                    break;
                }
            }

            cout << "ANNONCE " << i + 1
                 << " MENT " << hashes[depuis] << "\n";

            mensonges++;
        }
    }

    cout << "MENSONGES " << mensonges << "\n";

    return 0;
}