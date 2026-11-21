#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <limits>

struct Action {
    int tour;
    std::string type;
    std::string a;
    std::string b;
};

bool lireEntier(const std::string& texte, int& valeur)
{
    if (texte.empty()) return false;

    std::istringstream flux(texte);
    flux >> valeur;

    return !flux.fail() && flux.peek() == EOF;
}

std::vector<std::string> decouper(const std::string& texte, char separateur)
{
    std::vector<std::string> resultat;
    std::stringstream flux(texte);
    std::string element;

    while (std::getline(flux, element, separateur))
        resultat.push_back(element);

    if (!texte.empty() && texte.back() == separateur)
        resultat.push_back("");

    return resultat;
}

int main()
{
    std::vector<Action> actions;
    std::vector<int> captures;

    int ignores = 0;
    int sortie = 0;
    bool sortieDefinie = false;

    std::string ligne;

    while (std::getline(std::cin, ligne))
    {
        std::size_t egal = ligne.find('=');

        if (egal == std::string::npos)
        {
            ++ignores;
            continue;
        }

        std::string nom = ligne.substr(0, egal);
        std::string valeur = ligne.substr(egal + 1);

        if (nom == "NK_AGENT_SHOT")
        {
            for (const std::string& element : decouper(valeur, ','))
            {
                int n;

                if (!lireEntier(element, n) || captures.size() >= 8)
                {
                    ++ignores;
                    continue;
                }

                captures.push_back(n);
            }
        }
        else if (nom == "NK_AGENT_EXIT")
        {
            if (!lireEntier(valeur, sortie))
                ++ignores;
            else
                sortieDefinie = true;
        }
        else if (nom == "NK_AGENT_PAN" ||
                 nom == "NK_AGENT_MOVE" ||
                 nom == "NK_AGENT_ZOOM" ||
                 nom == "NK_AGENT_GRID")
        {
            auto champs = decouper(valeur, ':');

            int minimum = 3;

            if (nom == "NK_AGENT_ZOOM") minimum = 4;
            if (nom == "NK_AGENT_GRID") minimum = 2;

            int n;

            if (static_cast<int>(champs.size()) < minimum ||
                !lireEntier(champs[0], n))
            {
                ++ignores;
                continue;
            }

            std::string type;

            if (nom == "NK_AGENT_PAN") type = "PAN";
            if (nom == "NK_AGENT_MOVE") type = "MOVE";
            if (nom == "NK_AGENT_ZOOM") type = "ZOOM";
            if (nom == "NK_AGENT_GRID") type = "GRILLE";

            actions.push_back({
                n, type, champs[1],
                champs.size() > 2 ? champs[2] : ""
            });

            if (type == "ZOOM")
            {
                actions.back().b += " " + champs[3];
            }
        }
        else if (nom == "NK_AGENT_PACK")
        {
            int n;

            if (!lireEntier(valeur, n))
            {
                ++ignores;
                continue;
            }

            actions.push_back({n, "RANGE", "", ""});
        }
        else if (nom == "NK_AGENT_DROP" ||
                 nom == "NK_AGENT_CLICK")
        {
            for (const std::string& element : decouper(valeur, ';'))
            {
                std::vector<std::string> champs;
                int n;

                if (nom == "NK_AGENT_DROP")
                {
                    std::size_t p1 = element.find(':');
                    std::size_t p2 = element.find(':', p1 == std::string::npos ? p1 : p1 + 1);
                    std::size_t p3 = element.find(':', p2 == std::string::npos ? p2 : p2 + 1);

                    if (p1 == std::string::npos ||
                        p2 == std::string::npos ||
                        p3 == std::string::npos ||
                        !lireEntier(element.substr(0, p1), n))
                    {
                        ++ignores;
                        continue;
                    }

                    champs.push_back(element.substr(p1 + 1, p2 - p1 - 1));
                    champs.push_back(element.substr(p2 + 1, p3 - p2 - 1));
                    champs.push_back(element.substr(p3 + 1));

                    int compteur = 0;
                    for (const auto& a : actions)
                        if (a.type == "DEPOT") ++compteur;

                    if (compteur >= 8 || champs[2].empty())
                    {
                        ++ignores;
                        continue;
                    }

                    actions.push_back({n, "DEPOT", champs[2],
                                       champs[0] + " " + champs[1]});
                }
                else
                {
                    champs = decouper(element, ':');

                    if (champs.size() < 3 ||
                        !lireEntier(champs[0], n))
                    {
                        ++ignores;
                        continue;
                    }

                    int compteur = 0;
                    for (const auto& a : actions)
                        if (a.type == "CLIC") ++compteur;

                    if (compteur >= 8)
                    {
                        ++ignores;
                        continue;
                    }

                    actions.push_back({n, "CLIC", champs[1], champs[2]});
                }
            }
        }
        else
        {
            ++ignores;
        }
    }

    int nombreDepots = 0;
    int nombreClics = 0;

    for (const auto& a : actions)
    {
        if (a.type == "DEPOT") ++nombreDepots;
        if (a.type == "CLIC") ++nombreClics;
    }

    std::stable_sort(actions.begin(), actions.end(),
        [](const Action& a, const Action& b) {
            return a.tour < b.tour;
        });

    std::vector<bool> actionFaite(actions.size(), false);
    std::vector<bool> captureFaite(captures.size(), false);

    int dernierTour = 0;
    int maximum = 0;

    for (const auto& a : actions)
        if (a.tour > maximum) maximum = a.tour;

    for (int n : captures)
        if (n > 0) maximum = std::max(maximum, n - 1);

    bool arret = sortieDefinie && sortie > 0;

    if (arret)
        maximum = std::min(maximum, sortie - 1);

    for (int t = 0; t <= maximum; ++t)
    {
        dernierTour = t;

        const std::vector<std::string> ordre = {
            "PAN", "ZOOM", "DEPOT", "CLIC",
            "MOVE", "RANGE", "GRILLE"
        };

        for (const std::string& type : ordre)
        {
            for (std::size_t i = 0; i < actions.size(); ++i)
            {
                const Action& a = actions[i];

                if (a.tour != t || a.tour <= 0 || a.type != type)
                    continue;

                actionFaite[i] = true;

                std::cout << "TOUR " << t << " " << type;

                if (type == "DEPOT")
                    std::cout << " " << a.a << " " << a.b;
                else if (type == "PAN" || type == "MOVE" || type == "CLIC")
                    std::cout << " " << a.a << " " << a.b;
                else if (type == "ZOOM")
                    std::cout << " " << a.a << " " << a.b;
                else if (type == "GRILLE")
                    std::cout << " " << a.a;

                std::cout << '\n';
            }
        }

        for (std::size_t i = 0; i < captures.size(); ++i)
        {
            if (captures[i] == t + 1 && captures[i] > 0)
            {
                captureFaite[i] = true;
                std::cout << "TOUR " << t  << " CAPTURE\n";
            }
        }

        if (arret && t + 1 >= sortie)
            break;
    }

    int jamais = 0;

    for (bool faite : actionFaite)
        if (!faite) ++jamais;

    for (std::size_t i = 0; i < captures.size(); ++i)
        if (!captureFaite[i]) ++jamais;

    if (arret)
        std::cout << "ARRET " << dernierTour << '\n';
    else
        std::cout << "SANS_ARRET\n";

    std::cout << "JAMAIS " << jamais << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}