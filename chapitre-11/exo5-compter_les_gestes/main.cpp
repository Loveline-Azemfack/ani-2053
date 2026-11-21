#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>

using namespace std;

struct Tache {
    string nom;
    long long minimum = 0;
    long long parJour = 0;
    long long debut = 0;
    long long gestes = 0;
    long long attente = 0;
};

string formatTemps(long long secondes) {
    ostringstream resultat;
    resultat << secondes / 60 << ':'
             << setw(2) << setfill('0') << secondes % 60;
    return resultat.str();
}

int main() {
    string ligne;
    Tache tache;
    bool enCours = false;
    long long totalJour = 0;

    while (getline(cin, ligne)) {
        istringstream lecture(ligne);

        long long instant;
        string evenement;

        if (!(lecture >> instant >> evenement))
            continue;

        if (evenement == "DEBUT") {
            lecture >> tache.nom >> tache.minimum >> tache.parJour;

            tache.debut = instant;
            tache.gestes = 0;
            tache.attente = 0;

            enCours = true;
        }
        else if (evenement == "FIN") {
            string nom;
            lecture >> nom;

            if (enCours) {
                long long duree = instant - tache.debut;

                long long enTrop = tache.gestes - tache.minimum;
                if (enTrop < 0)
                    enTrop = 0;

                long long secondesJour =
                    (tache.attente * tache.parJour) / 1000;

                totalJour += secondesJour;

                cout << tache.nom
                     << " GESTES " << tache.gestes
                     << " EN_TROP " << enTrop
                     << " DUREE " << duree
                     << " ATTENTE " << tache.attente
                     << " JOUR " << formatTemps(secondesJour)
                     << '\n';

                enCours = false;
            }
        }
        else if (enCours) {
            if (evenement == "CLIC" ||
                evenement == "TOUCHE" ||
                evenement == "MOLETTE" ||
                evenement == "GLISSE") {

                tache.gestes++;

            }
            else if (evenement == "ATTENTE") {
                long long dureeAttente;
                lecture >> dureeAttente;
                tache.attente += dureeAttente;
            }
        }
    }

    if (enCours) {
        cout << tache.nom << " INACHEVEE\n";
    }

    cout << "TOTAL_JOUR " << formatTemps(totalJour) << '\n';

    return 0;
}