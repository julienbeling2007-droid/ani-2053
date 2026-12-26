#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

// Un besoin : un fichier demandé à un moment donné
struct Besoin {
    string nom;
    string moment;
};

int main() {
    // --- 1. Lecture de l'entrée -------------------------------------
    vector<Besoin> besoins;       // dans l'ordre des lignes BESOIN
    set<string> livres;           // fichiers présents dans le dossier livré
    vector<string> seance;        // actions essayées, dans l'ordre

    string ligne;
    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();

        istringstream iss(ligne);
        string mot;
        if (!(iss >> mot)) continue;   // ligne vide : on ignore

        if (mot == "BESOIN") {
            string nom, moment;
            iss >> nom >> moment;
            besoins.push_back({nom, moment});
        } else if (mot == "LIVRE") {
            string nom;
            iss >> nom;
            livres.insert(nom);
        } else if (mot == "SEANCE") {
            string a;
            while (iss >> a) seance.push_back(a);
        }
    }

    // --- 2. Simulation des essais -----------------------------------
    // Le dossier de travail démarre avec les fichiers livrés.
    set<string> dossier = livres;

    int essai = 0;
    int ajoutes = 0;

    while (true) {
        essai++;

        // Liste des moments à parcourir : LANCEMENT puis chaque action
        // de la séance (les doublons comptent).
        vector<string> moments;
        moments.push_back("LANCEMENT");
        for (const string& a : seance) moments.push_back(a);

        bool echec = false;

        for (const string& moment : moments) {
            // Pour ce moment, on parcourt les besoins dans l'ordre d'entrée
            for (const Besoin& b : besoins) {
                if (b.moment != moment) continue;
                if (dossier.count(b.nom)) continue;   // fichier présent

                // Premier fichier manquant : on note, on ajoute, on recommence
                cout << "ESSAI " << essai << " " << moment
                     << " MANQUE " << b.nom << "\n";
                dossier.insert(b.nom);
                ajoutes++;
                echec = true;
                break;
            }
            if (echec) break;
        }

        if (!echec) {
            // L'essai a traversé tous les moments sans manque
            cout << "ESSAI " << essai << " OK\n";
            break;
        }
    }

    // --- 3. Calcul des risques --------------------------------------
    // Un besoin est un risque si :
    //   - son moment n'est ni LANCEMENT ni une action de la séance ;
    //   - son fichier n'a pas été livré (on regarde les LIVRE d'origine,
    //     pas les ajouts faits pendant les essais) ;
    //   - on ne l'a pas déjà listé.
    set<string> seanceSet(seance.begin(), seance.end());
    vector<string> risques;
    set<string> vus;

    for (const Besoin& b : besoins) {
        if (b.moment == "LANCEMENT") continue;
        if (seanceSet.count(b.moment)) continue;
        if (livres.count(b.nom)) continue;
        if (vus.count(b.nom)) continue;
        vus.insert(b.nom);
        risques.push_back(b.nom);
    }

    // --- 4. Les trois lignes de fin --------------------------------
    cout << "ESSAIS " << essai << "\n";
    cout << "AJOUTES " << ajoutes << "\n";
    cout << "RISQUES";
    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& r : risques) cout << " " << r;
    }
    cout << "\n";

    return 0;
}