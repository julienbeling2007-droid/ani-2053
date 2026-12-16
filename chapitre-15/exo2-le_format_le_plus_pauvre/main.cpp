#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    unsigned long long nb_binaires = 0;
    unsigned long long nb_textes = 0;
    unsigned long long total_sommets = 0;

    string ligne;
    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        string commande;
        ss >> commande;

        if (commande == "FICHIER") {
            string nom;
            unsigned long long taille = 0;
            unsigned long long n = 0;
            ss >> nom >> taille >> n;

            unsigned long long taille_attendue = 84ULL + 50ULL * n;

            if (taille >= 84ULL && taille == taille_attendue) {
                unsigned long long sommets = 3ULL * n;
                cout << nom << " BINAIRE " << n << " TRIANGLES " << sommets << " SOMMETS\n";
                nb_binaires++;
                total_sommets += sommets;
            } else {
                cout << nom << " TEXTE\n";
                nb_textes++;
            }
        } else if (commande == "EXPORT") {
            string nom;
            unsigned long long t = 0;
            ss >> nom >> t;

            unsigned long long taille_export = 84ULL + 50ULL * t;
            cout << nom << " TAILLE " << taille_export << "\n";
        } else if (commande == "SOURCE") {
            vector<string> garde;
            vector<string> perdu;

            string propriete;
            while (ss >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    garde.push_back(propriete);
                } else {
                    perdu.push_back(propriete);
                }
            }

            cout << "GARDE";
            if (garde.empty()) {
                cout << " AUCUNE";
            } else {
                for (int i = 0; i < garde.size(); i++) {
                    cout << " " << garde[i];
                }
            }
            cout << "\n";

            cout << "PERDU";
            if (perdu.empty()) {
                cout << " AUCUNE";
            } else {
                for (int i = 0; i < perdu.size(); i++) {
                    cout << " " << perdu[i];
                }
            }
            cout << "\n";
        }
    }

    cout << "BINAIRES " << nb_binaires << "\n";
    cout << "TEXTES " << nb_textes << "\n";
    cout << "SOMMETS " << total_sommets << "\n";

    return 0;
}