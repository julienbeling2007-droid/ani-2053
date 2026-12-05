
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>

using namespace std;

// Informations concernant chaque membre
struct Membre {
    bool declare = false;
    bool ecrit = false;
    bool lu = false;
    string lieu;
};

int main() {

    unordered_map<string, Membre> membres;

    // Conserver l'ordre des declarations
    vector<string> ordre;

    // Associer chaque getter a son membre
    unordered_map<string, vector<string>> getters;

    // Conserver les getters qui ont ete appeles
    vector<string> appels;

    int ignores = 0;

    string ligne;

    // Lire toutes les lignes jusqu'a la fin de l'entree
    while (getline(cin, ligne)) {

        if (ligne.empty()) {
            continue;
        }

        istringstream iss(ligne);

        string lieu, type, nom, membre;

        iss >> lieu >> type;

        // Ignorer les lignes commentees
        if (type == "COMMENTE") {
            ignores++;
            continue;
        }

        if (type == "DECL") {

            iss >> nom;

            if (!membres[nom].declare) {
                membres[nom].declare = true;
                ordre.push_back(nom);
            }

        }

        else if (type == "ECRIT") {

            iss >> nom;

            if (!membres[nom].ecrit) {
                membres[nom].ecrit = true;
                membres[nom].lieu = lieu;
            }

        }

        else if (type == "LU") {

            iss >> nom;

            membres[nom].lu = true;

        }

        else if (type == "GETTER") {

            string getter;

            iss >> getter >> membre;

            getters[getter].push_back(membre);

        }

        else if (type == "APPEL") {

            string getter;

            iss >> getter;

            appels.push_back(getter);

        }
    }

    // Traiter les appels des getters
    for (const string& getter : appels) {

        for (const string& nom : getters[getter]) {

            membres[nom].lu = true;

        }
    }

    // Afficher les resultats
    int morts = 0;

    for (const string& nom : ordre) {

        Membre& m = membres[nom];

        cout << nom << " ";

        if (!m.ecrit) {

            cout << "JAMAIS_ECRIT" << endl;

        }

        else if (m.lu) {

            cout << "VIVANT" << endl;

        }

        else {

            cout << "MORT " << m.lieu << endl;

            morts++;

        }
    }

    cout << "MORTS " << morts << endl;

    cout << "IGNORES " << ignores << endl;

    return 0;
}
