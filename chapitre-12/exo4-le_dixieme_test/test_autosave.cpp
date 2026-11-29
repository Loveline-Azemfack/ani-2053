#include "NkRefAutosave.h"

#include <iostream>
#include <cstring>

using nkref::NkRefAutosave;
using nkentseu::NkString;

int main()
{
    int passed = 0;

    auto Test = [&](int number, const char* description, bool condition)
    {
        std::cout << number << ". " << description << " ";

        if (condition)
        {
            std::cout << "OK\n";
            ++passed;
        }
        else
        {
            std::cout << "ECHEC\n";
        }
    };

    // Test 1 : aucune modification.
    {
        NkRefAutosave autosave(10.0f);

        bool result = autosave.Tick(3600.0f);

        Test(1, "Aucune sauvegarde sans modification", !result);
    }

    // Test 2 : modification avant la fin de l'intervalle.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Touch();
        bool result = autosave.Tick(5.0f);

        Test(2, "Pas de sauvegarde avant l'intervalle", !result);
    }

    // Test 3 : sauvegarde à la fin de l'intervalle.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Touch();
        autosave.Tick(5.0f);
        bool result = autosave.Tick(5.0f);

        Test(3, "Sauvegarde a l'intervalle", result);
    }

    // Test 4 : pas de nouvelle sauvegarde sans modification.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Touch();
        autosave.Tick(10.0f);
        autosave.Saved();

        bool result = autosave.Tick(20.0f);

        Test(4, "Pas de nouvelle sauvegarde sans modification", !result);
    }

    // Test 5 : modification après une longue attente.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Tick(30.0f);
        autosave.Touch();

        bool result = autosave.Tick(0.0f);

        Test(5, "Sauvegarde immediate apres une longue attente", result);
    }

    // Test 6 : Saved annule une sauvegarde en attente.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Touch();
        autosave.Tick(5.0f);
        autosave.Saved();

        bool result = autosave.Tick(10.0f);

        Test(6, "Saved annule la sauvegarde en attente", !result);
    }

    // Test 7 : le chemin de sauvegarde est différent.
    {
        NkString documentPath("document.nkref");
        NkString backupPath = NkRefAutosave::BackupPath(documentPath);

        bool result = std::strcmp(
            documentPath.CStr(),
            backupPath.CStr()) != 0;

        Test(7, "Le chemin de sauvegarde est different", result);
    }

    // Test 8 : le chemin de sauvegarde commence par celui du document.
    {
        NkString documentPath("document.nkref");
        NkString backupPath = NkRefAutosave::BackupPath(documentPath);

        bool result = std::strncmp(
            backupPath.CStr(),
            documentPath.CStr(),
            std::strlen(documentPath.CStr())) == 0;

        Test(8, "Le chemin de sauvegarde commence par le document", result);
    }

    // Test 9 : un document sans nom possède un chemin de sauvegarde.
    {
        NkString documentPath;
        NkString backupPath = NkRefAutosave::BackupPath(documentPath);

        bool result = std::strcmp(
            backupPath.CStr(),
            "planche-sans-nom.nkref.auto") == 0;

        Test(9, "Un document sans nom possede une sauvegarde", result);
    }

    // Test 10 : une durée négative ne fait pas avancer le compteur.
    {
        NkRefAutosave autosave(10.0f);

        autosave.Touch();
        autosave.Tick(5.0f);
        autosave.Tick(-8.0f);

        bool beforeInterval = autosave.Tick(4.0f);
        bool atInterval = autosave.Tick(1.0f);

        Test(10, "Une duree negative ne fait pas avancer le compteur",
             !beforeInterval && atInterval);
    }

    if (passed == 10)
    {
        std::cout << "TOUS LES TESTS PASSENT\n";
        return 0;
    }

    std::cout << passed << "/10 TESTS PASSENT\n";
    return 1;
}