#include <iostream>
#include <string>
#include <set>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long elements, taille;
    cin >> elements >> taille;

    long long m;
    cin >> m;

    long long totalInverse = 0;
    long long totalInstantane = 0;
    long long plusCheres = 0;
    set<string> genres;

    for (long long i = 0; i < m; ++i) {
        string op;
        cin >> op;

        long long k = 0;
        long long inverse = 0;

        if (op == "REORDONNER") {
            inverse = 8;
        } else {
            cin >> k;

            if (op == "DEPLACER") {
                inverse = 8 + 4 * k;
            } else if (op == "TOURNER") {
                inverse = 4 + 4 * k;
            } else if (op == "SUPPRIMER") {
                inverse = k * (taille + 4);
            } else if (op == "RANGER") {
                inverse = 12 * k;
            } else if (op == "AJOUTER") {
                inverse = 4 * k;
            }
        }

        long long instantane = elements * taille;
        string retenu = (inverse < instantane) ? "INVERSE" : "INSTANTANE";

        cout << op << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU " << retenu << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;

        if (inverse >= instantane) {
            ++plusCheres;
        }

        genres.insert(op);

        if (op == "SUPPRIMER") {
            elements -= k;
        } else if (op == "AJOUTER") {
            elements += k;
        }
    }

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}