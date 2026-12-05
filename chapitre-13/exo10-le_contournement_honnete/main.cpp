
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        string mot;

        string droit, temoin, genre;
        string commentaire, reversible, retrait;

        int correction, livraison, fichiers;

        // Lire les informations du défaut
        cin >> nom;

        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> correction;
        cin >> mot >> livraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;

        // Appliquer les règles de décision dans l'ordre
        if (droit == "NON") {
            decision = "CONTOURNER";
            contourner++;
        }
        else if (temoin == "NON") {
            decision = "CHERCHER";
            chercher++;
        }
        else if (correction > livraison) {
            decision = "CONTOURNER_ET_TICKET";
            contourner++;
        }
        else {
            decision = "DESCENDRE";
            descendre++;
        }

        cout << nom << " " << decision;

        // Juger la qualité uniquement si on contourne
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET") {

            string qualite;

            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            }
            else {
                qualite = "HONNETE";
                honnetes++;
            }

            cout << " " << qualite;
        }

        // Ajouter ANNONCER pour une conception
        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            cout << " ANNONCER";
        }

        cout << '\n';
    }

    // Afficher les compteurs finaux
    cout << "DESCENDRE " << descendre << '\n';
    cout << "CONTOURNER " << contourner << '\n';
    cout << "CHERCHER " << chercher << '\n';
    cout << "HONNETES " << honnetes << '\n';

    return 0;
}
