#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<long long> minutes;
    std::vector<std::string> actions;
    long long m;
    std::string a;
    while (std::cin >> m >> a) {
        minutes.push_back(m);
        actions.push_back(a);
        if (a == "FIN") break;
    }

    const char* noms[5] = {"MESURE", "CARTE", "LISTE", "PROPOSITION", "SOURCE"};
    long long duree[5] = {0, 0, 0, 0, 0};
    long long premiere[4] = {-1, -1, -1, -1};
    long long premiereCarte = -1;
    long long sourceAvant = 0;
    long long temps = 0;

    if (!minutes.empty()) temps = minutes.back() - minutes.front();

    for (size_t i = 0; i + 1 < actions.size(); i++) {
        long long d = minutes[i + 1] - minutes[i];
        for (int k = 0; k < 5; k++) {
            if (actions[i] == noms[k]) {
                duree[k] += d;
                if (k < 4 && premiere[k] < 0) premiere[k] = static_cast<long long>(i);
            }
        }
        if (actions[i] == "CARTE" && premiereCarte < 0) premiereCarte = minutes[i];
    }
    for (size_t i = 0; i + 1 < actions.size(); i++) {
        if (actions[i] == "SOURCE" &&
            (premiereCarte < 0 || minutes[i] < premiereCarte))
            sourceAvant += minutes[i + 1] - minutes[i];
    }

    int livrables = 0;
    for (int k = 0; k < 4; k++)
        if (premiere[k] >= 0) livrables++;

    bool ordre = true;
    if (livrables == 4)
        for (int k = 0; k < 3; k++)
            if (premiere[k] > premiere[k + 1]) ordre = false;

    std::string verdict;
    if (livrables < 4) verdict = "INCOMPLET";
    else if (!ordre) verdict = "DESORDRE";
    else if (sourceAvant > 0) verdict = "SOURCE_TROP_TOT";
    else if (temps > 120) verdict = "HORS_TEMPS";
    else verdict = "METHODE_TENUE";

    for (int k = 0; k < 5; k++)
        std::cout << noms[k] << " " << duree[k] << "\n";
    std::cout << "SOURCE_AVANT_CARTE " << sourceAvant << "\n"
              << "LIVRABLES " << livrables << "\n"
              << "TEMPS " << temps << "\n"
              << "VERDICT " << verdict << "\n";
    return 0;
}