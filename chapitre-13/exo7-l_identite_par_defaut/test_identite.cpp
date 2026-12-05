#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

#include <cmath>
#include <cstdio>
#include <cstdint>

using namespace nkentseu::renderer;

struct Resultat {
    float ecartMax = 0.0f;
    std::uint64_t exacts = 0;
    std::uint64_t total = 0;
};

Resultat Mesurer(const NkView2D& vue, int largeur, int hauteur) {
    float matrice[16] = {};
    vue.ToProjectionMatrix(matrice);

    Resultat resultat;

    for (int y = 0; y <= hauteur; ++y) {
        for (int x = 0; x <= largeur; ++x) {
            const float nx =
                matrice[0] * static_cast<float>(x) +
                matrice[4] * static_cast<float>(y) +
                matrice[12];

            const float ny =
                matrice[1] * static_cast<float>(x) +
                matrice[5] * static_cast<float>(y) +
                matrice[13];

            const float px =
                0.0f + (nx + 1.0f) * 0.5f * static_cast<float>(largeur);

            const float py =
                0.0f + (1.0f - ny) * 0.5f * static_cast<float>(hauteur);

            const float erreurX =
                std::fabs(px - static_cast<float>(x));

            const float erreurY =
                std::fabs(py - static_cast<float>(y));

            const float erreur = std::fmax(erreurX, erreurY);

            if (erreur > resultat.ecartMax) {
                resultat.ecartMax = erreur;
            }

            if (erreur == 0.0f) {
                ++resultat.exacts;
            }

            ++resultat.total;
        }
    }

    return resultat;
}

int main() {
    const int dimensions[4][2] = {
        {800, 600},
        {1280, 720},
        {1920, 1080},
        {333, 217}
    };

    bool tousPassent = true;

    for (int i = 0; i < 4; ++i) {
        const int largeur = dimensions[i][0];
        const int hauteur = dimensions[i][1];

        NkView2D vue;
        vue.center = {
            static_cast<float>(largeur) / 2.0f,
            static_cast<float>(hauteur) / 2.0f
        };
        vue.size = {
            static_cast<float>(largeur),
            static_cast<float>(hauteur)
        };

        const Resultat resultat = Mesurer(vue, largeur, hauteur);

        const bool ok = resultat.ecartMax < 0.001f;

        std::printf(
            "identite %dx%d : ecart max %.9g pixel, %llu exacts sur %llu %s\n",
            largeur,
            hauteur,
            resultat.ecartMax,
            static_cast<unsigned long long>(resultat.exacts),
            static_cast<unsigned long long>(resultat.total),
            ok ? "OK" : "ECHEC"
        );

        if (!ok) {
            tousPassent = false;
        }
    }

    NkView2D vueZoomee;
    vueZoomee.center = {400.0f, 300.0f};
    vueZoomee.size = {400.0f, 300.0f};

    const Resultat temoin = Mesurer(vueZoomee, 800, 600);

    const bool temoinOK = temoin.ecartMax > 1.0f;

    std::printf(
        "temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
        temoin.ecartMax,
        temoinOK ? "OK" : "ECHEC"
    );

    if (!temoinOK) {
        tousPassent = false;
    }

    if (tousPassent) {
        std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
    }

    std::printf("CERTAINS TESTS ECHOUENT\n");
    return 1;
}