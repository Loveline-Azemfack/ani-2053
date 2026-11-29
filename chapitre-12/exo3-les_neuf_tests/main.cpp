#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// Représente les différentes fautes possibles.
struct Fautes
{
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;
    bool secoursEstDoc = false;
    bool secoursFixe = false;
    bool sansNomVide = false;
};

// Composant de sauvegarde automatique à tester.
class Autosave
{
private:
    int intervalle;
    int tempsEcoule = 0;
    bool change = false;
    Fautes fautes;

public:
    Autosave(int i, const Fautes& f)
        : intervalle(i), fautes(f)
    {
    }

    void Touch()
    {
        change = true;

        if (fautes.depuisModif)
        {
            tempsEcoule = 0;
        }
    }

    bool Tick(int d)
    {
        if (fautes.zeroIgnore && d <= 0)
        {
            return false;
        }

        if (d > 0 || (d < 0 && fautes.negatifCompte))
        {
            tempsEcoule += d;
        }

        bool intervalleAtteint;

        if (fautes.strict)
        {
            intervalleAtteint = tempsEcoule > intervalle;
        }
        else
        {
            intervalleAtteint = tempsEcoule >= intervalle;
        }

        if (fautes.sansSalete)
        {
            return intervalleAtteint;
        }

        return change && intervalleAtteint;
    }

    void Saved()
    {
        if (!fautes.savedGardeSalete)
        {
            change = false;
        }

        if (!fautes.savedGardeTemps)
        {
            tempsEcoule = 0;
        }
    }
};

// Détermine le chemin du fichier de secours.
string secours(const string& document, const Fautes& fautes)
{
    if (fautes.secoursFixe)
    {
        return "secours.nkref.auto";
    }

    if (fautes.secoursEstDoc)
    {
        return document;
    }

    if (document.empty() && fautes.sansNomVide)
    {
        return "";
    }

    if (document.empty())
    {
        return "planche-sans-nom.nkref.auto";
    }

    return document + ".auto";
}

// Vérifie si une faute est présente.
bool contient(const vector<string>& liste, const string& faute)
{
    for (const string& element : liste)
    {
        if (element == faute)
        {
            return true;
        }
    }

    return false;
}

// Convertit les noms de fautes en options utilisables.
Fautes creerFautes(const vector<string>& liste)
{
    Fautes f;

    f.sansSalete = contient(liste, "SANS_SALETE");
    f.depuisModif = contient(liste, "DEPUIS_MODIF");
    f.savedGardeTemps = contient(liste, "SAVED_GARDE_TEMPS");
    f.savedGardeSalete = contient(liste, "SAVED_GARDE_SALETE");
    f.strict = contient(liste, "STRICT");
    f.zeroIgnore = contient(liste, "ZERO_IGNORE");
    f.negatifCompte = contient(liste, "NEGATIF_COMPTE");
    f.secoursEstDoc = contient(liste, "SECOURS_EST_DOC");
    f.secoursFixe = contient(liste, "SECOURS_FIXE");
    f.sansNomVide = contient(liste, "SANS_NOM_VIDE");

    return f;
}

// Exécute les neuf tests et retourne les numéros échoués.
vector<int> executerTests(const Fautes& f)
{
    vector<int> echecs;

    // TEST 1 : sans modification, aucune sauvegarde en une heure.
    {
        Autosave a(60, f);
        bool reussi = false;

        for (int i = 0; i < 3600; i++)
        {
            if (a.Tick(1))
            {
                reussi = true;
            }
        }

        if (reussi)
        {
            echecs.push_back(1);
        }
    }

    // TESTS 2 ET 3 : même composant.
    {
        Autosave a(60, f);
        a.Touch();

        bool tropTot = false;

        for (int i = 0; i < 59; i++)
        {
            if (a.Tick(1))
            {
                tropTot = true;
            }
        }

        if (tropTot)
        {
            echecs.push_back(2);
        }

        // Le 60e appel doit déclencher la sauvegarde.
        if (!a.Tick(1))
        {
            echecs.push_back(3);
        }
    }

    // TESTS 4 ET 5 : même composant.
    {
        Autosave a(60, f);
        a.Touch();

        for (int i = 0; i < 60; i++)
        {
            a.Tick(1);
        }

        a.Saved();

        bool sauvegardeInattendue = false;

        for (int i = 0; i < 120; i++)
        {
            if (a.Tick(1))
            {
                sauvegardeInattendue = true;
            }
        }

        if (sauvegardeInattendue)
        {
            echecs.push_back(4);
        }

        a.Touch();

        if (!a.Tick(0))
        {
            echecs.push_back(5);
        }
    }

    // TEST 6 : Saved doit remettre le temps à zéro.
    {
        Autosave a(10, f);
        a.Touch();
        a.Saved();

        bool sauvegardeInattendue = false;

        for (int i = 0; i < 100; i++)
        {
            if (a.Tick(1))
            {
                sauvegardeInattendue = true;
            }
        }

        if (sauvegardeInattendue)
        {
            echecs.push_back(6);
        }
    }

    // TEST 7 : le secours ne doit pas être le document.
    {
        string document = "D:/planches/personnages.nkref";

        if (secours(document, f) == document)
        {
            echecs.push_back(7);
        }
    }

    // TEST 8 : le secours doit commencer par le chemin du document.
    {
        string document = "D:/planches/personnages.nkref";
        string resultat = secours(document, f);

        if (resultat.compare(0, document.size(), document) != 0)
        {
            echecs.push_back(8);
        }
    }

    // TEST 9 : un document sans nom doit avoir un secours.
    {
        if (secours("", f).empty())
        {
            echecs.push_back(9);
        }
    }

    return echecs;
}

int main()
{
    string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    vector<string> anglesMorts;

    // Lecture des variantes jusqu'à la fin de l'entrée.
    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        istringstream flux(ligne);

        string nom;
        flux >> nom;

        vector<string> listeFautes;
        string faute;

        while (flux >> faute)
        {
            if (faute != "AUCUN")
            {
                listeFautes.push_back(faute);
            }
        }

        Fautes f = creerFautes(listeFautes);

        vector<int> echecs = executerTests(f);

        if (echecs.empty())
        {
            cout << nom << " PASSE\n";
        }
        else
        {
            cout << nom << " ECHOUE";

            for (int numero : echecs)
            {
                cout << " " << numero;
            }

            cout << '\n';
        }

        // Les variantes saines ne comptent pas dans le bilan.
        if (!listeFautes.empty())
        {
            if (echecs.empty())
            {
                nonDetectes++;
                anglesMorts.push_back(nom);
            }
            else
            {
                detectes++;
            }
        }
    }

    cout << "DETECTES " << detectes << '\n';
    cout << "NON_DETECTES " << nonDetectes << '\n';

    cout << "ANGLE_MORT";

    if (anglesMorts.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : anglesMorts)
        {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}