#include <iostream>
#include <string>
#include <map>

int main() {
    std::map<std::string, long long> dossiers;
    long long racine = 0, f = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' '))
            ligne.pop_back();
        if (ligne.empty()) continue;
        f++;
        std::string::size_type p = ligne.find('/');
        if (p == std::string::npos) racine++;
        else dossiers[ligne.substr(0, p)]++;
    }

    long long d = dossiers.size();
    std::string deborde = "AUCUN";
    if (d >= 2) {
        std::string meilleur;
        long long max = -1;
        for (const auto& kv : dossiers) {
            if (kv.second > max) { max = kv.second; meilleur = kv.first; }
        }
        bool ok = max >= 6;
        for (const auto& kv : dossiers) {
            if (kv.first != meilleur && max < 3 * kv.second) ok = false;
        }
        if (ok) deborde = meilleur;
    }

    for (const auto& kv : dossiers)
        std::cout << kv.first << " " << kv.second << "\n";
    std::cout << "RACINE " << racine << "\n"
              << "DOSSIERS " << d << "\n"
              << "FICHIERS " << f << "\n"
              << "DEBORDE " << deborde << "\n";
    return 0;
}