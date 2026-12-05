#include <iostream>
#include <string>

using namespace std;

int main() {
    string etiquette;
    long long W, H;
    cin >> etiquette >> W >> H;

    long long cx, cy, zoom;
    cin >> etiquette >> cx >> cy >> etiquette >> zoom;

    int n;
    cin >> n;

    int reparés = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++) {
        string nom, genre;
        long long x, y;

        cin >> nom >> genre >> x >> y;

        long long px = (x - cx) * zoom + W / 2;
        long long py = (y - cy) * zoom + H / 2;

        long long ax, ay;
        long long bx, by;
        long long vouluX, vouluY;

        if (genre == "MONDE") {
            ax = x;
            ay = y;

            bx = px;
            by = py;

            vouluX = px;
            vouluY = py;
        }
        else if (genre == "MAIN") {
            ax = px;
            ay = py;

            bx = (px - cx) * zoom + W / 2;
            by = (py - cy) * zoom + H / 2;

            vouluX = px;
            vouluY = py;
        }
        else {
            ax = x;
            ay = y;

            bx = px;
            by = py;

            vouluX = x;
            vouluY = y;
        }

        bool justeAvant = (ax == vouluX && ay == vouluY);
        bool justeApres = (bx == vouluX && by == vouluY);

        string statut;

        if (justeAvant && justeApres) {
            statut = "INTACT";
            intacts++;
        }
        else if (!justeAvant && justeApres) {
            statut = "REPARE";
            reparés++;
        }
        else {
            statut = "CASSE";
            casses++;
        }

        cout << nom << " AVANT " << ax << " " << ay
             << " APRES " << bx << " " << by
             << " " << statut << '\n';
    }

    cout << "REPARES " << reparés << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}