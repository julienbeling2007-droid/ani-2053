#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long S = 0;
    if (!(std::cin >> S)) return 0;

    int N = 0;
    if (!(std::cin >> N)) return 0;

    long long memoire = 0;
    long long flux = 0;
    long long refuses = 0;

    for (int i = 0; i < N; ++i) {
        std::string nom;
        long long frequence = 0;
        long long canaux = 0;
        long long bits = 0;
        long long duree = 0;
        long long fichier = 0;

        std::cin >> nom >> frequence >> canaux >> bits >> duree >> fichier;

        if (bits != 8 && bits != 16 && bits != 24 && bits != 32) {
            std::cout << nom << " REFUSE\n";
            ++refuses;
            continue;
        }

        // Multiplications d'abord, division par 1000 à la fin, arrondie vers le bas.
        const long long brut = frequence * canaux * (bits / 8) * duree / 1000;

        // Pourcentage : part du brut que le fichier occupe, arrondie vers le bas.
        const long long pourcent = fichier * 100 / brut;

        if (brut > S) {
            std::cout << nom << ' ' << brut << ' ' << pourcent << " FLUX\n";
            ++flux;
        } else {
            std::cout << nom << ' ' << brut << ' ' << pourcent << " MEMOIRE\n";
            memoire += brut;
        }
    }

    std::cout << "MEMOIRE " << memoire << '\n';
    std::cout << "FLUX " << flux << '\n';
    std::cout << "REFUSES " << refuses << '\n';

    return 0;
}