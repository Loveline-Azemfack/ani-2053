#include <iostream>
#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

using namespace std;

int main()
{
    NkRefAutosave sauvegarde(60.0f);
    NkRefAutosaveModif modification(60.0f);

    for (int i = 0; i < 600; ++i)
    {
        sauvegarde.Tick(1.0f);
        modification.Tick(1.0f);
    }

    sauvegarde.Touch();
    modification.Touch();

    bool resultatSauvegarde = sauvegarde.Tick(1.0f);
    bool resultatModification = modification.Tick(1.0f);

    cout << "distinguishes : save "
         << (resultatSauvegarde ? "OK" : "FAILED")
         << ", change "
         << (resultatModification ? "OK" : "FAILED")
         << '\n';

    int secoursSauvegarde = 0;
    int secoursModification = 0;

    sauvegarde.Saved();
    modification.Saved();

    for (int i = 1; i <= 3600; ++i)
    {
        if (i == 150)
        {
            sauvegarde.Touch();
            modification.Touch();
        }

        if (sauvegarde.Tick(1.0f))
        {
            if (secoursSauvegarde == 0)
                secoursSauvegarde = i;

            sauvegarde.Saved();
        }

        if (modification.Tick(1.0f))
        {
            if (secoursModification == 0)
                secoursModification = i;

            modification.Saved();
        }
    }

    cout << "since the save : touch 150, backup "
         << secoursSauvegarde
         << ", window " << secoursSauvegarde - 150
         << ", before leaving : "
         << (secoursSauvegarde <= 170 ? "yes" : "no")
         << '\n';

    cout << "since the change : touch 150, backup "
         << secoursModification
         << ", window " << secoursModification - 150
         << ", before leaving : "
         << (secoursModification <= 170 ? "yes" : "no")
         << '\n';

    return 0;
}