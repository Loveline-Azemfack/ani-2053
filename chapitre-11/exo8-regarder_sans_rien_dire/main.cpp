#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

struct Observation {
    std::string nom;
    int secondes;
    int ordre;
};

struct Contournement {
    std::string nom;
    int nombre = 0;
    int premiereObservation = 0;
    int ordre = 0;
    bool dit = false;
};

int convertirTemps(const std::string& temps)
{
    int minutes = 0;
    int secondes = 0;
    char deuxPoints;

    std::istringstream flux(temps);
    flux >> minutes >> deuxPoints >> secondes;

    return minutes * 60 + secondes;
}

int main()
{
    int n;
    std::string mot;

    std::cin >> mot >> n;

    std::vector<Observation> observations;
    int horsSeance = 0;

    for (int i = 0; i < n; ++i)
    {
        std::string temps;
        std::string nom;

        std::cin >> temps >> nom;

        int secondes = convertirTemps(temps);

        if (secondes > 1200)
        {
            ++horsSeance;
        }
        else
        {
            observations.push_back({nom, secondes, i});
        }
    }

    int m;
    std::cin >> mot >> m;

    std::vector<std::string> cites;

    for (int i = 0; i < m; ++i)
    {
        std::string nom;
        std::cin >> nom;
        cites.push_back(nom);
    }

    std::vector<Contournement> contournements;

    for (const Observation& observation : observations)
    {
        auto it = std::find_if(
            contournements.begin(),
            contournements.end(),
            [&](const Contournement& c)
            {
                return c.nom == observation.nom;
            }
        );

        if (it == contournements.end())
        {
            Contournement nouveau;
            nouveau.nom = observation.nom;
            nouveau.nombre = 1;
            nouveau.premiereObservation = observation.secondes;
            nouveau.ordre = observation.ordre;

            contournements.push_back(nouveau);
        }
        else
        {
            ++it->nombre;

            if (observation.secondes < it->premiereObservation)
            {
                it->premiereObservation = observation.secondes;
                it->ordre = observation.ordre;
            }
        }
    }

    for (Contournement& c : contournements)
    {
        c.dit = std::find(
            cites.begin(),
            cites.end(),
            c.nom
        ) != cites.end();
    }

    std::stable_sort(
        contournements.begin(),
        contournements.end(),
        [](const Contournement& a, const Contournement& b)
        {
            if (a.nombre != b.nombre)
                return a.nombre > b.nombre;

            if (a.premiereObservation != b.premiereObservation)
                return a.premiereObservation < b.premiereObservation;

            return a.ordre < b.ordre;
        }
    );

    int nonDits = 0;
    int total = 0;
    int totalNonDit = 0;

    for (const Contournement& c : contournements)
    {
        std::cout << c.nom << " " << c.nombre << " "
                  << (c.dit ? "DIT" : "NON_DIT") << '\n';

        total += c.nombre;

        if (!c.dit)
        {
            ++nonDits;
            totalNonDit += c.nombre;
        }
    }

    int partNonDite = 0;

    if (total > 0)
        partNonDite = (100 * totalNonDit) / total;

    std::cout << "NON_DITS " << nonDits << '\n';
    std::cout << "PART_NON_DITE " << partNonDite << '\n';

    std::vector<std::string> ditsSansVu;

    for (const std::string& nom : cites)
    {
        bool trouve = false;

        for (const Contournement& c : contournements)
        {
            if (c.nom == nom)
            {
                trouve = true;
                break;
            }
        }

        if (!trouve)
            ditsSansVu.push_back(nom);
    }

    std::cout << "DIT_SANS_VU";

    if (ditsSansVu.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const std::string& nom : ditsSansVu)
            std::cout << " " << nom;
    }

    std::cout << '\n';
    std::cout << "HORS_SEANCE " << horsSeance << '\n';

    return 0;
}