#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) n = 0;
    std::vector<std::string> groupes[4];
    long long offerts = 0, dettes = 0, ecartes = 0;
    for (long long i = 0; i < n; i++) {
        std::string genre;
        if (!(std::cin >> genre)) break;
        if (genre == "QUESTION") {
            std::string nom, rep, valeur, cout;
            if (!(std::cin >> nom >> rep >> valeur >> cout)) break;
            if (rep == "OUI") {
                offerts++;
                continue;
            }
            bool forte = (valeur == "FORTE");
            bool faible = (cout == "FAIBLE");
            int v;
            if (forte && faible) v = 0;
            else if (forte) v = 1;
            else if (faible) v = 2;
            else v = 3;
            groupes[v].push_back(nom);
        } else {
            std::string nom;
            if (!(std::cin >> nom)) break;
            if (genre == "DETTE") dettes++;
            else ecartes++;
        }
    }
    const char* verdicts[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"};
    long long manques = 0;
    for (int v = 0; v < 4; v++) {
        for (const auto& nom : groupes[v])
            std::cout << nom << " " << verdicts[v] << "\n";
        manques += static_cast<long long>(groupes[v].size());
    }
    std::string liste;
    if (manques == 0) liste = "VIDE";
    else if (manques >= 3 && groupes[3].empty()) liste = "SANS_REFUS";
    else liste = "DECIDEE";
    std::cout << "OFFERTS " << offerts << "\n"
              << "MANQUES " << manques << "\n"
              << "DETTES " << dettes << "\n"
              << "ECARTES " << ecartes << "\n"
              << "LISTE " << liste << "\n";
    return 0;
}