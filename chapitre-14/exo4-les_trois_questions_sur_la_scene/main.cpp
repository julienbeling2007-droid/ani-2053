#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

int main() {
    std::vector<std::string> membres, promesses;
    std::set<std::string> vm, vp, appelants, apps;
    long long corps = 0;
    bool moteur = false;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' '))
            ligne.pop_back();
        std::istringstream in(ligne);
        std::string genre;
        if (!(in >> genre)) continue;
        if (genre == "MEMBRE") {
            std::string nom;
            if (in >> nom && vm.insert(nom).second) membres.push_back(nom);
        } else if (genre == "METHODE") {
            std::string nom, acces;
            if (in >> nom >> acces && acces == "PUBLIQUE" && vp.insert(nom).second)
                promesses.push_back(nom);
        } else if (genre == "CORPS") {
            std::string nom;
            long long l;
            if (in >> nom >> l) corps += l;
        } else if (genre == "APPEL") {
            std::string chemin;
            if (!(in >> chemin)) continue;
            if (!appelants.insert(chemin).second) continue;
            if (chemin.compare(0, 7, "Engine/") == 0 || chemin.compare(0, 7, "Kernel/") == 0)
                moteur = true;
            else if (chemin.compare(0, 13, "Applications/") == 0) {
                std::string reste = chemin.substr(13);
                apps.insert(reste.substr(0, reste.find('/')));
            }
        }
    }

    std::string appele;
    if (appelants.empty()) appele = "PERSONNE";
    else if (moteur) appele = "MOTEUR";
    else if (apps.size() == 1) appele = "UNE_APPLICATION " + *apps.begin();
    else appele = "APPLICATIONS " + std::to_string(apps.size());

    std::cout << "POSSEDE " << membres.size();
    for (const auto& m : membres) std::cout << " " << m;
    std::cout << "\nAPPELE_PAR " << appele << "\n"
              << "APPELANTS " << appelants.size() << "\n"
              << "PROMET " << promesses.size();
    for (const auto& p : promesses) std::cout << " " << p;
    std::cout << "\nCORPS_EVITES " << corps << "\n"
              << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";
    return 0;
}