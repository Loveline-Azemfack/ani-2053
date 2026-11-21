#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage : mesure.exe <nombre_images>\n";
        return 1;
    }

    const int nombreImages = std::atoi(argv[1]);

    if (nombreImages <= 0)
    {
        std::cerr << "Le nombre d'images doit etre positif.\n";
        return 1;
    }

    // Construction de la planche.
    nkref::NkRefBoard board;

    for (int i = 0; i < nombreImages; ++i)
    {
        board.AddItem(
            { static_cast<float>(i * 110), 0.0f },
            100,
            80,
            nkentseu::NkString()
        );
    }

    // Source identique de 1000 octets pour chaque image.
    unsigned char source[1000];

    for (int i = 0; i < 1000; ++i)
        source[i] = static_cast<unsigned char>(i % 256);

    std::vector<nkref::NkRefFileImage> images(nombreImages);

    for (int i = 0; i < nombreImages; ++i)
    {
        images[i].data = source;
        images[i].size = 1000;
    }

    // Vue par défaut.
    nkref::NkRefView view;

    // Sérialisation : 20 répétitions.
    nkentseu::NkVector<nkentseu::uint8> donnees;

    nkentseu::NkChrono chronoEcriture;

    for (int i = 0; i < 20; ++i)
    {
        nkref::NkRefSerialize(
            donnees,
            board,
            images.data(),
            view,
            false,
            true
        );
    }

    double tempsEcriture =
        chronoEcriture.Elapsed().ToMilliseconds() / 20.0;

    // Désérialisation : 20 répétitions.
    nkentseu::NkVector<nkref::NkRefLoadedItem> elementsCharges;
    nkentseu::NkVector<nkref::NkRefStroke> traitsCharges;

    nkref::NkRefView vueChargee;
    bool themeSombre = false;
    bool afficherGrille = true;

    nkentseu::NkChrono chronoLecture;

    for (int i = 0; i < 20; ++i)
    {
        if (!nkref::NkRefDeserialize(
            donnees.Data(),
            donnees.Size(),
            elementsCharges,
            traitsCharges,
            vueChargee,
            themeSombre,
            afficherGrille
        ))
        {
            std::cerr << "Erreur pendant la deserialisation.\n";
            return 1;
        }
    }

    double tempsLecture =
        chronoLecture.Elapsed().ToMilliseconds() / 20.0;

    // Résultat.
    std::cout << std::fixed << std::setprecision(3);

    std::cout
        << "images : " << nombreImages
        << ", bytes : " << donnees.Size()
        << ", write : " << tempsEcriture << " ms"
        << ", read : " << tempsLecture << " ms\n";

    return 0;
}