#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) n = 0;
    std::vector<std::string> ordre;
    std::map<std::string, std::set<std::string>> apps;
    std::map<std::string, long long> nbCom;
    for (long long i = 0; i < n; i++) {
        std::string app, lieu, et;
        if (!(std::cin >> app >> lieu >> et)) break;
        if (apps.find(et) == apps.end()) ordre.push_back(et);
        apps[et].insert(app);
        nbCom[et]++;
    }
    long long m = 0;
    if (!(std::cin >> m)) m = 0;
    std::map<std::string, std::string> endroit;
    std::map<std::string, long long> casse;
    for (long long i = 0; i < m; i++) {
        std::string et, lieu;
        long long a;
        if (!(std::cin >> et >> lieu >> a)) break;
        auto it = casse.find(et);
        if (it == casse.end() || a < it->second) {
            casse[et] = a;
            endroit[et] = lieu;
        }
    }
    long long b = 0, l = 0, evites = 0, total = 0;
    for (const auto& et : ordre) {
        long long k = apps[et].size();
        if (k >= 2) {
            b++;
            evites += nbCom[et];
            std::cout << et << " BIBLIOTHEQUE " << k << " CORRIGER ";
            if (casse.count(et)) {
                std::cout << endroit[et] << " CASSE " << casse[et] << "\n";
                total += casse[et];
            } else {
                std::cout << "AUCUN\n";
            }
        } else {
            l++;
            std::cout << et << " LOCAL " << k << "\n";
        }
    }
    std::cout << "BIBLIOTHEQUE " << b << "\n"
              << "LOCAUX " << l << "\n"
              << "COMMENTAIRES_EVITES " << evites << "\n"
              << "CASSE_TOTAL " << total << "\n";
    return 0;
}