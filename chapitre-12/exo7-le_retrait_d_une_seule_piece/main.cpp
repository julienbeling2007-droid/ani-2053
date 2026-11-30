#include <iostream>
#include <string>
#include <vector>
#include <sstream>

struct Patch {
    std::string nom;
    long long lignes = 0;
    long long contacts = 0;
    long long touchees = 0;

    long long risque() const {
        return contacts + touchees;
    }

    std::string verdict() const {
        return (touchees == 0) ? "AJOUT" : "MODIFICATION";
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Patch> patches;
    Patch courant;
    bool aCourant = false;
    bool fichierExistant = false;
    bool dansBloc = false;

    auto finaliser = [&]() {
        if (aCourant) {
            patches.push_back(courant);
            aCourant = false;
        }
    };

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back();

        if (ligne.empty())
            continue;

        if (ligne.rfind("PATCH ", 0) == 0) {
            finaliser();
            courant = Patch();
            courant.nom = ligne.substr(6);
            aCourant = true;
            fichierExistant = false;
            dansBloc = false;
        }
        else if (ligne.rfind("FICHIER ", 0) == 0) {
            std::istringstream iss(ligne);
            std::string mot, nom, type;
            iss >> mot >> nom >> type;
            fichierExistant = (type == "EXISTANT");
            dansBloc = false;
        }
        else {
            if (!aCourant)
                continue;

            char signe = ligne[0];

            if (signe == '+' || signe == '-') {
                courant.lignes++;

                if (fichierExistant) {
                    if (signe == '-')
                        courant.touchees++;

                    if (!dansBloc) {
                        courant.contacts++;
                        dansBloc = true;
                    }
                }
            }
            else if (signe == '=') {
                if (fichierExistant)
                    dansBloc = false;
            }
        }
    }

    finaliser();

    if (patches.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (const Patch& p : patches) {
        std::cout << p.nom
                  << " LIGNES " << p.lignes
                  << " CONTACTS " << p.contacts
                  << " TOUCHEES " << p.touchees
                  << " RISQUE " << p.risque()
                  << " VERDICT " << p.verdict()
                  << '\n';
    }

    std::size_t minRisque = 0;
    std::size_t minLignes = 0;

    for (std::size_t i = 1; i < patches.size(); ++i) {
        if (patches[i].risque() < patches[minRisque].risque())
            minRisque = i;

        if (patches[i].lignes < patches[minLignes].lignes)
            minLignes = i;
    }

    std::cout << "LE_PLUS_SUR " << patches[minRisque].nom << '\n';
    std::cout << "LE_PLUS_COURT " << patches[minLignes].nom << '\n';

    return 0;
}