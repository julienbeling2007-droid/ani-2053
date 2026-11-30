#include <iostream>
#include <string>
#include <vector>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mot;
    std::cin >> mot; // "INTOUCHABLES"
    int k;
    std::cin >> k;
    std::set<std::string> intouchables;
    for (int i = 0; i < k; ++i) {
        std::string x;
        std::cin >> x;
        intouchables.insert(x);
    }

    int n;
    std::cin >> n;

    int purs = 0, aRevoir = 0, filetsAPoser = 0;
    std::vector<std::string> prets;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::cin >> nom;

        int b;
        std::cin >> b;
        std::vector<std::string> besoins(b);
        for (int j = 0; j < b; ++j) std::cin >> besoins[j];

        int t;
        std::cin >> t;
        std::vector<std::string> modifs(t);
        for (int j = 0; j < t; ++j) std::cin >> modifs[j];

        int e;
        std::cin >> e;

        // --- Règle 1 : LIEU ---
        std::string lieu = "FICHIER_PUR";
        bool glue = false, decouper = false;
        for (const auto& bes : besoins) {
            if (bes == "FENETRE" || bes == "SOURIS" ||
                bes == "CLAVIER" || bes == "GPU") {
                glue = true;
            } else if (bes == "DISQUE" || bes == "HORLOGE" ||
                       bes == "RESEAU") {
                decouper = true;
            }
        }
        if (glue) lieu = "GLUE";
        else if (decouper) lieu = "DECOUPER";

        // --- Règle 2 : TOUCHE ---
        std::string touche = "INTACT";
        for (const auto& m : modifs) {
            if (intouchables.count(m)) {
                touche = "REVOIR " + m;
                break; // première dans l'ordre du composant
            }
        }

        // --- Règle 3 : FILET ---
        std::string filet = (e == 0) ? "FILET_D_ABORD" : "FILET_EXISTANT";

        // --- Compteurs ---
        if (lieu == "FICHIER_PUR") ++purs;
        if (touche != "INTACT") ++aRevoir;
        if (filet == "FILET_D_ABORD") ++filetsAPoser;
        if (touche == "INTACT" && filet == "FILET_EXISTANT") {
            prets.push_back(nom);
        }

        std::cout << nom << ' ' << lieu << ' ' << touche << ' ' << filet << '\n';
    }

    std::cout << "PURS " << purs << '\n';
    std::cout << "A_REVOIR " << aRevoir << '\n';
    std::cout << "FILETS_A_POSER " << filetsAPoser << '\n';

    std::cout << "PRETS";
    if (prets.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const auto& p : prets) std::cout << ' ' << p;
    }
    std::cout << '\n';

    return 0;
}