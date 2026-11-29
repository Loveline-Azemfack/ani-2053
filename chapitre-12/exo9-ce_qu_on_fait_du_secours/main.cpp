#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

int main()
{
    string nom;
    string mot;
    string document;
    string secours;
    string verrou;

    int proposes = 0;
    int effaces = 0;
    int lectureSeule = 0;

    while (cin >> nom >> mot >> document >> mot >> secours >> mot >> verrou)
    {
        string action;

        if (verrou == "PRIS")
        {
            action = "LECTURE_SEULE";
            lectureSeule++;
        }
        else if (secours == "-")
        {
            if (document != "-")
            {
                action = "OUVRIR_DOCUMENT";
            }
            else
            {
                action = "PLANCHE_VIDE";
            }
        }
        else if (document == "-")
        {
            action = "PROPOSER SANS_NOM";
            proposes++;
        }
        else
        {
            long long dateDocument = stoll(document);
            long long dateSecours = stoll(secours);

            if (dateSecours <= dateDocument)
            {
                action = "EFFACER_SECOURS";
                effaces++;
            }
            else
            {
                long long duree = dateSecours - dateDocument;
                long long minutes = duree / 60;
                long long secondes = duree % 60;

                cout << nom << " PROPOSER "
                     << minutes << ":"
                     << setfill('0') << setw(2) << secondes
                     << setfill(' ') << '\n';

                proposes++;
                continue;
            }
        }

        cout << nom << " " << action << '\n';
    }

    cout << "PROPOSES " << proposes << '\n';
    cout << "EFFACES " << effaces << '\n';
    cout << "LECTURE_SEULE " << lectureSeule << '\n';

    return 0;
}