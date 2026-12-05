#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string etiquette;
    int W, H;

    cin >> etiquette >> W >> H;

    vector<vector<int>> texture(H, vector<int>(W));

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int i = 0; i < k; i++) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> image(H, vector<int>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                cin >> image[y][x];
            }
        }

        bool flipX = (flip == "X" || flip == "XY");
        bool flipY = (flip == "Y" || flip == "XY");

        int pixelX = -1;
        int pixelY = -1;
        int attendu = 0;

        for (int y = 0; y < H && pixelX == -1; y++) {
            for (int x = 0; x < W; x++) {
                int sourceX = flipX ? W - 1 - x : x;
                int sourceY = flipY ? H - 1 - y : y;

                int valeur = texture[sourceY][sourceX];

                if (valeur != texture[y][x]) {
                    pixelX = x;
                    pixelY = y;
                    attendu = valeur;
                    break;
                }
            }
        }

        if (pixelX == -1) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;
        }

        int differences = 0;

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int sourceX = flipX ? W - 1 - x : x;
                int sourceY = flipY ? H - 1 - y : y;

                if (image[y][x] != texture[sourceY][sourceX]) {
                    differences++;
                }
            }
        }

        if (differences == 0) {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << attendu << " OK\n";
        } else {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << attendu
                 << " ECHEC " << differences << "\n";

            echecs++;
        }
    }

    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}