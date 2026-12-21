#include <iostream>
#include <string>
#include <deque>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long profondeur, valeur;
    if (!(cin >> profondeur >> valeur)) return 0;

    deque<long long> passe;
    deque<long long> futur;

    long long dernierGeste = 0;
    long long empiles = 0;
    long long fusionnes = 0;
    long long oublies = 0;

    string ordre;

    while (cin >> ordre) {
        if (ordre == "AVANT") {
            long long g;
            cin >> g;

            if (g != 0 && g == dernierGeste && !passe.empty()) {
                ++fusionnes;
            } else {
                dernierGeste = g;
                passe.push_back(valeur);
                ++empiles;
                futur.clear();

                while ((long long)passe.size() > profondeur) {
                    passe.pop_front();
                    ++oublies;
                }
            }
        } else if (ordre == "POSER") {
            long long v;
            cin >> v;
            valeur = v;
        } else if (ordre == "FIN") {
            dernierGeste = 0;
        } else if (ordre == "ANNULER") {
            if (passe.empty()) {
                cout << "ANNULER RIEN\n";
            } else {
                futur.push_back(valeur);
                valeur = passe.back();
                passe.pop_back();
                dernierGeste = 0;
                cout << "ANNULER " << valeur << '\n';
            }
        } else if (ordre == "REFAIRE") {
            if (futur.empty()) {
                cout << "REFAIRE RIEN\n";
            } else {
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();
                dernierGeste = 0;
                cout << "REFAIRE " << valeur << '\n';
            }
        } else if (ordre == "VIDER") {
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    cout << "VALEUR " << valeur << '\n';
    cout << "PASSES " << passe.size() << '\n';
    cout << "FUTURS " << futur.size() << '\n';
    cout << "EMPILES " << empiles << '\n';
    cout << "FUSIONNES " << fusionnes << '\n';
    cout << "OUBLIES " << oublies << '\n';

    return 0;
}