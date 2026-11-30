#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string kw;
    std::cin >> kw;  // INTERVALLE
    long long I;
    std::cin >> I;

    std::string kw2;
    std::cin >> kw2;  // DOCUMENT
    std::string chemin;
    std::cin >> chemin;

    long long E = 0;        // temps écoulé depuis dernière sauvegarde réussie
    long long t = 0;        // instant courant
    bool change = false;
    bool disqueOK = true;
    int sauvegardes = 0;
    int echecs = 0;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "TOUCH") {
            change = true;
        } else if (cmd == "TICK") {
            long long d;
            std::cin >> d;
            if (d > 0) {
                E += d;
                t += d;
            }
            // On pose la question quoi qu'il arrive
            if (change && E >= I) {
                if (disqueOK) {
                    std::cout << t << " SECOURS\n";
                    ++sauvegardes;
                    // Saved()
                    change = false;
                    E = 0;
                } else {
                    std::cout << t << " ECHEC\n";
                    ++echecs;
                    // Pas de Saved : change et E inchangés
                }
            }
        } else if (cmd == "CTRL_S") {
            if (disqueOK) {
                std::cout << t << " MANUELLE\n";
                // Saved()
                change = false;
                E = 0;
            } else {
                std::cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        } else if (cmd == "DISQUE") {
            std::string etat;
            std::cin >> etat;
            disqueOK = (etat == "OK");
        }
    }

    std::cout << "SAUVEGARDES " << sauvegardes << '\n';
    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << '\n';
    std::cout << "SECOURS_NOM ";
    if (chemin == "-") {
        std::cout << "planche-sans-nom.nkref.auto";
    } else {
        std::cout << chemin << ".auto";
    }
    std::cout << '\n';

    return 0;
}