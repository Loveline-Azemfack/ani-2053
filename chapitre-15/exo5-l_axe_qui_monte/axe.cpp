#include "NKRenderer/Mesh/NkDAELoader.h"

#include <iostream>

using namespace nkentseu;
using namespace nkentseu::renderer;

void AfficherSommets(const char *nom, const NkString &chemin) {
    NkGLTFMeshData donnees;

    if (!LoadDAE(chemin, donnees)) {
        std::cout << nom << " : REFUSE\n";
        return;
    }

    std::cout << nom << " : " << donnees.vertices.Size()
              << " sommets\n";

    for (usize i = 0; i < donnees.vertices.Size(); ++i) {
        const NkVec3f &position = donnees.vertices[i].pos;

        std::cout << "("
                  << position.x << ", "
                  << position.y << ", "
                  << position.z << ")\n";
    }
}

int main() {
    AfficherSommets("zup.dae", NkString("zup.dae"));
    AfficherSommets("yup.dae", NkString("yup.dae"));

    return 0;
}
