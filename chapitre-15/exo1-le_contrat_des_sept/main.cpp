#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Une ligne du contrat regroupe 3 informations
struct LigneContrat {
    string format;
    string propriete;
    string etat;
};

int main() {
    // 1. Lire le contrat
    int n = 0;
    cin >> n;

    vector<LigneContrat> contrat;
    for (int i = 0; i < n; i++) {
        LigneContrat ligne;
        cin >> ligne.format >> ligne.propriete >> ligne.etat;
        contrat.push_back(ligne);
    }

    // 2. Préparer les compteurs et la liste des formats à documenter
    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;
    vector<string> a_documenter;

    // 3. Lire et traiter chaque demande
    int m = 0;
    cin >> m;

    for (int i = 0; i < m; i++) {
        string format, propriete;
        cin >> format >> propriete;

        // Chercher le couple (format, propriete) dans le contrat
        string etat_trouve = "";
        for (int j = 0; j < n; j++) {
            if (contrat[j].format == format && contrat[j].propriete == propriete) {
                etat_trouve = contrat[j].etat;
                break; // On a trouvé, inutile de continuer la boucle
            }
        }

        // Déterminer le verdict et mettre à jour les compteurs
        string verdict;
        if (etat_trouve == "LU") {
            verdict = "PORTE";
            portees++;
        } else if (etat_trouve == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            definitives++;
        } else if (etat_trouve == "CHARGEUR_NON") {
            verdict = "PERDU_REVISABLE";
            revisables++;
        } else {
            verdict = "MUET";
            muettes++;

            // Vérifier si ce format est déjà dans a_documenter
            bool deja_present = false;
            for (int k = 0; k < a_documenter.size(); k++) {
                if (a_documenter[k] == format) {
                    deja_present = true;
                    break;
                }
            }
            if (!deja_present) {
                a_documenter.push_back(format);
            }
        }

        cout << format << " " << propriete << " " << verdict << "\n";
    }

    // 4. Afficher les 5 lignes de bilan
    cout << "PORTEES " << portees << "\n";
    cout << "DEFINITIVES " << definitives << "\n";
    cout << "REVISABLES " << revisables << "\n";
    cout << "MUETTES " << muettes << "\n";

    cout << "A_DOCUMENTER";
    if (a_documenter.empty()) {
        cout << " AUCUN";
    } else {
        for (int i = 0; i < a_documenter.size(); i++) {
            cout << " " << a_documenter[i];
        }
    }
    cout << "\n";

    return 0;
}