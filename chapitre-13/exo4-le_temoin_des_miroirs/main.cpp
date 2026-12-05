
#include <iostream>
#include <string>

using namespace std;

int main() {
    string moteur;
    int n;

    cin >> moteur >> moteur;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        int x, y, w, h, fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // Coordonnees attendues par le temoin
        int u0_attendu = x;
        int v0_attendu = y;
        int u1_attendu = x + w;
        int v1_attendu = y + h;

        // Appliquer le retournement horizontal
        if (fx == 1) {
            int temp = u0_attendu;
            u0_attendu = u1_attendu;
            u1_attendu = temp;
        }

        // Appliquer le retournement vertical
        if (fy == 1) {
            int temp = v0_attendu;
            v0_attendu = v1_attendu;
            v1_attendu = temp;
        }

        // Coordonnees fournies par le moteur
        int u0_moteur = x;
        int v0_moteur = y;
        int u1_moteur = x + w;
        int v1_moteur = y + h;

        if (moteur == "AVEC_CORRECTION") {
            u0_moteur = u0_attendu;
            v0_moteur = v0_attendu;
            u1_moteur = u1_attendu;
            v1_moteur = v1_attendu;
        }

        // Determiner le verdict
        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        } else if (
            u0_moteur == u0_attendu &&
            v0_moteur == v0_attendu &&
            u1_moteur == u1_attendu &&
            v1_moteur == v1_attendu
        ) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << u0_moteur << " "
             << v0_moteur << " "
             << u1_moteur << " "
             << v1_moteur << " "
             << verdict << '\n';
    }

    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';

    if (echecs > 0) {
        cout << "DEFAUT_PROUVE OUI\n";
    } else {
        cout << "DEFAUT_PROUVE NON\n";
    }

    return 0;
}
