#include <iostream>
#include <string>

int main()
{
    int n;
    std::cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; ++i)
    {
        std::string nom, mot;
        std::string droit, temoin, genre;
        std::string commentaire, reversible, retrait;
        int correction, livraison, fichiers;

        std::cin >> nom
                 >> mot >> droit
                 >> mot >> temoin
                 >> mot >> genre
                 >> mot >> correction
                 >> mot >> livraison
                 >> mot >> fichiers
                 >> mot >> commentaire
                 >> mot >> reversible
                 >> mot >> retrait;

        std::string decision;
        std::string qualite;

        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        else
        {
            decision = "DESCENDRE";
        }

        if (decision == "DESCENDRE")
        {
            ++descendre;
        }
        else if (decision == "CHERCHER")
        {
            ++chercher;
        }
        else
        {
            ++contourner;

            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
                ++honnetes;
            }
        }

        std::cout << nom << " " << decision;

        if (!qualite.empty())
        {
            std::cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            std::cout << " ANNONCER";
        }

        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << descendre << '\n';
    std::cout << "CONTOURNER " << contourner << '\n';
    std::cout << "CHERCHER " << chercher << '\n';
    std::cout << "HONNETES " << honnetes << '\n';

    return 0;
}