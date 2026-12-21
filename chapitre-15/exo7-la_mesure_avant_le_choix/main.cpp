#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long taille, profondeur, budget;
    if (!(cin >> taille >> profondeur >> budget)) return 0;

    long long parElement = taille * profondeur;
    long long seuil = budget / parElement;

    long long planches = 0;
    long long n;

    while (cin >> n) {
        ++planches;

        long long coutTotal = taille * n * profondeur;

        long long num = coutTotal * 100;
        long long den = 1048576LL;
        long long centiemes = (2 * num + den) / (2 * den);

        string verdict = (coutTotal <= budget) ? "INSTANTANE" : "INVERSE";

        cout << n << " COUT " << coutTotal << " MIO "
             << (centiemes / 100) << '.'
             << setw(2) << setfill('0') << (centiemes % 100)
             << setfill(' ') << " VERDICT " << verdict << '\n';
    }

    cout << "PLANCHES " << planches << '\n';
    cout << "PAR_ELEMENT " << parElement << '\n';
    cout << "SEUIL " << seuil << '\n';

    return 0;
}