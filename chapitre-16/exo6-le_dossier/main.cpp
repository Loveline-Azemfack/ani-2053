#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

struct Fichier {
    string chemin;
    long long lignes;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers;

    for (int i = 0; i < n; ++i) {
        Fichier f;
        cin >> f.chemin >> f.lignes;
        fichiers.push_back(f);
    }

    int m;
    cin >> m;

    vector<string> besoins;

    for (int i = 0; i < m; ++i) {
        string chemin;
        cin >> chemin;
        besoins.push_back(chemin);
    }

    string programme;
    string etatProgramme = "PROGRAMME MANQUE";

    for (const Fichier& f : fichiers) {
        if (f.chemin.find('/') == string::npos &&
            f.chemin.size() >= 4 &&
            f.chemin.substr(f.chemin.size() - 4) == ".exe") {

            programme = f.chemin;

            string nom = programme;
            transform(nom.begin(), nom.end(), nom.begin(),
                      [](unsigned char c) {
                          return static_cast<char>(tolower(c));
                      });

            if (nom == "a.exe" ||
                nom.find("debug") != string::npos) {
                etatProgramme = "PROGRAMME DOUTEUX " + programme;
            } else {
                etatProgramme = "PROGRAMME OK " + programme;
            }

            break;
        }
    }

    cout << etatProgramme << '\n';

    vector<string> absents;

    for (const string& besoin : besoins) {
        bool trouve = false;

        for (const Fichier& f : fichiers) {
            if (f.chemin == besoin) {
                trouve = true;
                break;
            }
        }

        if (!trouve) {
            absents.push_back(besoin);
        }
    }

    if (absents.empty()) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";

        for (const string& nom : absents) {
            cout << " " << nom;
        }

        cout << '\n';
    }

    bool exemple = false;
    bool modeEmploi = false;
    bool manques = false;
    bool contact = false;
    bool modeTropLong = false;

    int sources = 0;
    vector<string> aRetirer;

    for (const Fichier& f : fichiers) {
        if (f.chemin.find("exemples/") == 0 &&
            f.chemin.size() > 9) {
            exemple = true;
        }

        if (f.chemin == "LISEZMOI.txt") {
            modeEmploi = f.lignes >= 1 && f.lignes <= 11;
            modeTropLong = f.lignes > 11;
        }

        if (f.chemin == "MANQUES.txt" && f.lignes >= 1) {
            manques = true;
        }

        if (f.chemin == "CONTACT.txt" && f.lignes >= 1) {
            contact = true;
        }

        bool source = false;

        size_t pos = f.chemin.find_last_of('/');
        string nom = pos == string::npos
                         ? f.chemin
                         : f.chemin.substr(pos + 1);

        if (nom.size() >= 4 &&
            nom.substr(nom.size() - 4) == ".cpp") {
            source = true;
        }

        if (nom.size() >= 2 &&
            nom.substr(nom.size() - 2) == ".h") {
            source = true;
        }

        if (nom.size() >= 4 &&
            nom.substr(nom.size() - 4) == ".hpp") {
            source = true;
        }

        if (nom.size() >= 4 &&
            nom.substr(nom.size() - 4) == ".inl") {
            source = true;
        }

        string chemin = f.chemin;
        size_t debut = 0;

        while (debut < chemin.size()) {
            size_t fin = chemin.find('/', debut);

            if (fin == string::npos) {
                fin = chemin.size();
            }

            if (chemin.substr(debut, fin - debut) == "src") {
                source = true;
            }

            debut = fin + 1;
        }

        if (source) {
            ++sources;
            aRetirer.push_back(f.chemin);
        }
    }

    cout << "EXEMPLE " << (exemple ? "OK" : "MANQUE") << '\n';

    if (modeEmploi) {
        cout << "MODE_D_EMPLOI OK\n";
    } else if (modeTropLong) {
        cout << "MODE_D_EMPLOI TROP_LONG\n";
    } else {
        cout << "MODE_D_EMPLOI MANQUE\n";
    }

    cout << "MANQUES " << (manques ? "OK" : "MANQUE") << '\n';
    cout << "CONTACT " << (contact ? "OK" : "MANQUE") << '\n';

    cout << "SOURCES " << sources << '\n';
    cout << "A_RETIRER";

    if (aRetirer.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : aRetirer) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    bool livrable =
        etatProgramme == "PROGRAMME OK " + programme &&
        !programme.empty() &&
        absents.empty() &&
        exemple &&
        modeEmploi &&
        manques &&
        contact &&
        sources == 0;

    cout << "VERDICT "
         << (livrable ? "LIVRABLE" : "A_REPRENDRE")
         << '\n';

    return 0;
}