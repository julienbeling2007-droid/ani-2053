#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;

    long long format = 0;
    long long exportateur = 0;
    long long chargeur = 0;
    long long inexplique = 0;
    long long aVerifier = 0;
    long long questions = 0;
    long long chargeurHorsDeCause = 0;

    for (long long i = 0; i < n; ++i) {
        string propriete, r1, r2, r3;
        cin >> propriete >> r1 >> r2 >> r3;

        string cause;
        string action;
        int q = 0;

        if (r1 != "OUI") {
            q = 1;
            if (r1 == "NON") {
                cause = "FORMAT";
                action = "CHANGER_DE_FORMAT";
                ++format;
                ++chargeurHorsDeCause;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LA_NORME";
                ++aVerifier;
            }
        } else if (r2 != "OUI") {
            q = 2;
            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                ++exportateur;
                ++chargeurHorsDeCause;
            } else {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                ++aVerifier;
            }
        } else if (r3 != "OUI") {
            q = 3;
            if (r3 == "NON") {
                cause = "CHARGEUR";
                action = "CORRIGER_LE_CHARGEUR";
                ++chargeur;
            } else {
                cause = "A_VERIFIER";
                action = "LIRE_LE_CHARGEUR";
                ++aVerifier;
            }
        } else {
            q = 3;
            cause = "INEXPLIQUE";
            action = "CHERCHER_AILLEURS";
            ++inexplique;
        }

        questions += q;

        cout << propriete << ' ' << cause << ' ' << action << ' ' << q << '\n';
    }

    cout << "FORMAT " << format << '\n';
    cout << "EXPORTATEUR " << exportateur << '\n';
    cout << "CHARGEUR " << chargeur << '\n';
    cout << "INEXPLIQUE " << inexplique << '\n';
    cout << "A_VERIFIER " << aVerifier << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CHARGEUR_HORS_DE_CAUSE " << chargeurHorsDeCause << '\n';

    return 0;
}