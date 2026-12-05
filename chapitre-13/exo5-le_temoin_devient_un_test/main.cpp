
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot;
    int W, H;

    cin >> mot >> W >> H;

    // Lire la texture originale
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

    // Traiter chaque test
    for (int t = 0; t < k; t++) {
        string nom, flip;
        cin >> nom >> flip;

        // Lire l'image réellement obtenue
        vector<vector<int>> obtenu(H, vector<int>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                cin >> obtenu[y][x];
            }
        }

        // Construire l'image attendue
        vector<vector<int>> attendu(H, vector<int>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int xSource = x;
                int ySource = y;

                if (flip == "X" || flip == "XY") {
                    xSource = W - 1 - x;
                }

                if (flip == "Y" || flip == "XY") {
                    ySource = H - 1 - y;
                }

                attendu[y][x] = texture[ySource][xSource];
            }
        }

        // Chercher le premier pixel qui distingue
        bool trouve = false;
        int pixelX = 0;
        int pixelY = 0;
        int valeurAttendue = 0;

        for (int y = 0; y < H && !trouve; y++) {
            for (int x = 0; x < W && !trouve; x++) {
                if (attendu[y][x] != texture[y][x]) {
                    trouve = true;
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendu[y][x];
                }
            }
        }

        // Si aucun pixel ne distingue, le test est aveugle
        if (!trouve) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;
        }

        // Comparer tous les pixels
        int differences = 0;

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (obtenu[y][x] != attendu[y][x]) {
                    differences++;
                }
            }
        }

        // Afficher le résultat
        if (differences == 0) {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " OK\n";
        } else {
            cout << nom << " PIXEL "
                 << pixelX << " " << pixelY
                 << " ATTENDU " << valeurAttendue
                 << " ECHEC " << differences << '\n';

            echecs++;
        }
    }

    // Afficher les statistiques finales
    cout << "AVEUGLES " << aveugles << '\n';
    cout << "ECHECS " << echecs << '\n';

    return 0;
}
