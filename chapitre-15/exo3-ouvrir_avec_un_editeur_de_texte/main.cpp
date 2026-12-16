#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int sommets = 0;
    int uv = 0;
    int normales = 0;
    int faces = 0;
    int triangles = 0;
    bool uv_utilisees = false;
    vector<string> objets;

    string ligne;
    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        stringstream ss(ligne);
        string mot;
        if (!(ss >> mot)) {
            continue;
        }

        if (mot == "v") {
            sommets++;
        } else if (mot == "vt") {
            uv++;
        } else if (mot == "vn") {
            normales++;
        } else if (mot == "o") {
            string nom;
            if (ss >> nom) {
                objets.push_back(nom);
            }
        } else if (mot == "f") {
            faces++;
            int nb_coins = 0;
            string coin;

            while (ss >> coin) {
                nb_coins++;

                // Vérifier si le coin contient une UV non vide (a/b ou a/b/c, mais pas a//c)
                size_t pos_slash = coin.find('/');
                if (pos_slash != string::npos) {
                    if (pos_slash + 1 < coin.size() && coin[pos_slash + 1] != '/') {
                        uv_utilisees = true;
                    }
                }
            }

            if (nb_coins >= 3) {
                triangles += nb_coins - 2;
            }
        }
    }

    cout << "SOMMETS " << sommets << "\n";
    cout << "UV " << uv << "\n";
    cout << "NORMALES " << normales << "\n";
    cout << "FACES " << faces << "\n";
    cout << "TRIANGLES " << triangles << "\n";
    cout << "UV_UTILISEES " << (uv_utilisees ? "OUI" : "NON") << "\n";

    cout << "OBJETS " << objets.size();
    for (int i = 0; i < objets.size(); i++) {
        cout << " " << objets[i];
    }
    cout << "\n";

    return 0;
}