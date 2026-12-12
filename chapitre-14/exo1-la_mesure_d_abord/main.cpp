#include <iostream>
#include <string>
#include <set>

int main() {
    long long n;
    if (!(std::cin >> n)) n = 0;
    long long f = 0, r = 0, g = 0;
    std::set<std::string> dossiers;
    for (long long i = 0; i < n; i++) {
        std::string chemin, genre;
        long long lignes;
        if (!(std::cin >> chemin >> lignes >> genre)) break;
        if (genre == "PROJET") continue;
        f++;
        if (genre == "REGLES") r += lignes;
        else if (genre == "GLUE") g += lignes;
        std::string::size_type p = chemin.rfind('/');
        if (p == std::string::npos) dossiers.insert(".");
        else dossiers.insert(chemin.substr(0, p));
    }
    std::string rapport;
    if (r == 0 && g == 0) rapport = "AUCUN";
    else if (r == 0) rapport = "SANS_REGLES";
    else if (g == 0) rapport = "SANS_GLUE";
    else if (g >= r) rapport = "1:" + std::to_string((2 * g + r) / (2 * r));
    else rapport = std::to_string((2 * r + g) / (2 * g)) + ":1";

    long long d = dossiers.size();
    std::string lecture = f == 0 ? "AUCUNE" : (d >= 2 ? "PAR_DOSSIERS" : "BOUT_EN_BOUT");

    std::cout << "FICHIERS " << f << "\n"
              << "LIGNES " << r + g << "\n"
              << "REGLES " << r << "\n"
              << "GLUE " << g << "\n"
              << "RAPPORT " << rapport << "\n"
              << "DOSSIERS " << d << "\n"
              << "LECTURE " << lecture << "\n";
    return 0;
}