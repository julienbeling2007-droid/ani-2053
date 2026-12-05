
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

struct Ligne {
    int numero;
    string auteur;
    vector<int> dependances;
    string texte;
    bool gardee = true;
};

int main() {
    string mot;
    int r;

    // Lire les lignes nécessaires au défaut
    cin >> mot >> r;

    vector<int> defaut(r);

    for (int i = 0; i < r; i++) {
        cin >> defaut[i];
    }

    // Lire le nombre de lignes du programme
    int n;
    cin >> n;

    string ligneTexte;
    getline(cin, ligneTexte);

    vector<Ligne> lignes(n);

    // Lire toutes les lignes du programme
    for (int i = 0; i < n; i++) {
        getline(cin, ligneTexte);

        istringstream iss(ligneTexte);

        int numero, d;
        string auteur;

        iss >> numero >> auteur >> d;

        lignes[numero - 1].numero = numero;
        lignes[numero - 1].auteur = auteur;

        for (int j = 0; j < d; j++) {
            int dependance;
            iss >> dependance;
            lignes[numero - 1].dependances.push_back(dependance);
        }

        // Recuperer le reste de la ligne, espaces compris
        getline(iss, lignes[numero - 1].texte);

        if (!lignes[numero - 1].texte.empty() &&
            lignes[numero - 1].texte[0] == ' ') {
            lignes[numero - 1].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;

    vector<int> decisives;

    // Essayer de supprimer les lignes de la derniere a la premiere
    for (int k = n; k >= 1; k--) {
        essais++;

        // Enlever temporairement la ligne k
        lignes[k - 1].gardee = false;

        // Verifier si une ligne gardee depend de k
        bool compilationImpossible = false;

        for (int i = 0; i < n; i++) {
            if (!lignes[i].gardee) {
                continue;
            }

            for (int dep : lignes[i].dependances) {
                if (dep == k) {
                    compilationImpossible = true;
                    break;
                }
            }

            if (compilationImpossible) {
                break;
            }
        }

        // Si le programme ne compile plus, remettre la ligne
        if (compilationImpossible) {
            lignes[k - 1].gardee = true;
            refus++;
            continue;
        }

        // Verifier si le defaut existe toujours
        bool defautPresent = true;

        for (int numero : defaut) {
            if (!lignes[numero - 1].gardee) {
                defautPresent = false;
                break;
            }
        }

        // Si le defaut disparait, la ligne est decisive
        if (!defautPresent) {
            lignes[k - 1].gardee = true;
            decisives.push_back(k);
        }
    }

    // Afficher les lignes gardees dans l'ordre
    int lignesGardees = 0;

    for (int i = 0; i < n; i++) {
        if (lignes[i].gardee) {
            cout << lignes[i].numero << " "
                 << lignes[i].texte << '\n';

            lignesGardees++;
        }
    }

    // Trier les lignes decisives dans l'ordre croissant
    sort(decisives.begin(), decisives.end());

    cout << "LIGNES " << lignesGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    cout << "DECISIVES";
    for (int numero : decisives) {
        cout << " " << numero;
    }
    cout << '\n';

    // Determiner le verdict
    int plusPetiteApp = -1;

    for (int numero : decisives) {
        if (lignes[numero - 1].auteur == "APP") {
            if (plusPetiteApp == -1 || numero < plusPetiteApp) {
                plusPetiteApp = numero;
            }
        }
    }

    if (plusPetiteApp != -1) {
        cout << "VERDICT REGARDEZ_LIGNE "
             << plusPetiteApp << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}
