#include "D:\Projets\Rihen\Nkentseu\Applications\NkDames/src/Dames/NkDamesRegles.h"
#include <iostream>

using namespace nkentseu;
using namespace nkentseu::jeux;

struct Resultat {
    int32 tours, blancs, noirs;
    NkDamesCamp gagnant;
    bool ok;
};

Resultat JouerPartie() {
    NkDamesPartie p;
    int32 tours = 0;
    NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
    bool valide = true;
    while (!p.EstTerminee(gagnant) && tours < 1000) {
        NkVector<NkDamesCoup> coups;
        p.CoupsLegaux(coups);
        if (coups.Size() == 0 || !p.Jouer(coups[0])) {
            valide = false;
            break;
        }
        ++tours;
    }
    NkVector<NkDamesCoup> restants;
    p.CoupsLegaux(restants);
    bool fini = p.EstTerminee(gagnant);
    valide = valide && fini && restants.Size() == 0 && gagnant != p.Trait();
    return {tours, p.CompterPieces(NkDamesCamp::NK_BLANC), p.CompterPieces(NkDamesCamp::NK_NOIR), gagnant, valide};
}

int main() {
    Resultat a = JouerPartie(), b = JouerPartie();
    bool identique = a.ok && b.ok && a.tours == b.tours && a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant;
    std::cout << "partie : " << a.tours << " coups, blancs " << a.blancs << " pieces, noirs " << a.noirs << " pieces, gagnant " << (a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR") << (a.ok ? " OK" : " ECHEC") << '\n';
    std::cout << "rejouee : " << (identique ? "identique OK" : "differente ECHEC") << '\n';
    std::cout << (identique ? "TOUS LES TESTS PASSENT" : "ECHEC") << '\n';
    return identique ? 0 : 1;
}