
#include <iostream>
#include <string>

using namespace std;

int main() {
    string mot;
    int W, H;

    // Lire la taille de la fenêtre
    cin >> mot >> W >> H;

    // Lire les paramètres de la vue
    int cx, cy, z;
    cin >> mot >> cx >> cy >> mot >> z;

    // Lire le nombre d'objets
    int n;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    // Traiter chaque objet
    for (int i = 0; i < n; i++) {
        string nom, genre;
        int x, y;

        cin >> nom >> genre >> x >> y;

        // Calculer la position voulue
        int vouluX = x;
        int vouluY = y;

        if (genre == "MONDE" || genre == "MAIN") {
            vouluX = (x - cx) * z + W / 2;
            vouluY = (y - cy) * z + H / 2;
        }

        // Position dessinée avant la correction
        int avantX = x;
        int avantY = y;

        // Position dessinée après la correction
        int apresX = (x - cx) * z + W / 2;
        int apresY = (y - cy) * z + H / 2;

        // Déterminer si les positions sont correctes
        bool justeAvant = (avantX == vouluX && avantY == vouluY);
        bool justeApres = (apresX == vouluX && apresY == vouluY);

        string statut;

        if (justeAvant && justeApres) {
            statut = "INTACT";
            intacts++;
        } else if (!justeAvant && justeApres) {
            statut = "REPARE";
            repares++;
        } else {
            statut = "CASSE";
            casses++;
        }

        // Afficher le résultat
        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << '\n';
    }

    // Afficher les compteurs
    cout << "REPARES " << repares << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}
