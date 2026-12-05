
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {

    // 1. Lire les couts des quatre questions
    string mot;
    int c1, c2, c3, c4;

    cin >> mot >> c1 >> c2 >> c3 >> c4;

    // 2. Lire le nombre de defauts
    int n;
    cin >> n;

    // 3. Initialiser les compteurs
    int chez = 0;
    int enDessous = 0;
    int total = 0;

    vector<string> plusUneHeure;

    // 4. Traiter chaque defaut
    for (int i = 0; i < n; i++) {

        string nom;
        string etiquette;
        string arrive;
        string lu;
        string ailleurs;
        string temoin;

        // Lire toutes les reponses
        cin >> nom;
        cin >> etiquette >> arrive;
        cin >> etiquette >> lu;
        cin >> etiquette >> ailleurs;
        cin >> etiquette >> temoin;

        int q = 0;
        int minutes = 0;

        string etage;

        // Question 1 : ARRIVE
        q++;
        minutes += c1;

        if (arrive == "NON") {

            etage = "CHEZ_VOUS";

        }
        else {

            // Question 2 : LU
            q++;
            minutes += c2;

            if (lu == "NON") {

                etage = "EN_DESSOUS";

            }
            else {

                // Question 3 : AILLEURS
                q++;
                minutes += c3;

                if (ailleurs == "ECHOUE") {

                    etage = "EN_DESSOUS";

                }
                else {

                    // Question 4 : TEMOIN
                    q++;
                    minutes += c4;

                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    }
                    else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        // Compter les defauts selon leur etage
        if (etage == "CHEZ_VOUS") {
            chez++;
        }
        else {
            enDessous++;
        }

        // Ajouter les minutes au total
        total += minutes;

        // Memoriser les defauts de plus de 60 minutes
        if (minutes > 60) {
            plusUneHeure.push_back(nom);
        }

        // Afficher le resultat du defaut
        cout << nom << " " << etage << " "
             << q << " " << minutes << endl;
    }

    // 5. Afficher les resultats finaux
    cout << "CHEZ_VOUS " << chez << endl;
    cout << "EN_DESSOUS " << enDessous << endl;
    cout << "MINUTES " << total << endl;

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {

        cout << " AUCUN";

    }
    else {

        for (int i = 0; i < plusUneHeure.size(); i++) {
            cout << " " << plusUneHeure[i];
        }
    }

    cout << endl;

    return 0;
}
