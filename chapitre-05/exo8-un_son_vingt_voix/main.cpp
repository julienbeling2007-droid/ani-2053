#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long D = 0, C = 0;
    if (!(std::cin >> D >> C)) return 0;

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<long long> t(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> t[i];
    }

    std::vector<long long> voix(N, 0);
    std::vector<long long> retard(N, 0);
    std::vector<bool> coupe(N, false);

    // 1) Une voix par lecture : compter les lectures actives à l'instant t[i].
    // Fin exclue : une lecture finit à t[j] + D ; elle est active si t[i] < t[j] + D.
    std::deque<long long> ends;
    for (int i = 0; i < N; ++i) {
        while (!ends.empty() && ends.front() <= t[i]) {
            ends.pop_front();
        }
        const long long end = t[i] + D;
        if (end > t[i]) {
            ends.push_back(end);
        }
        voix[i] = (long long)ends.size();
    }

    // 2) Fichier rechargé à chaque lecture : chargements séquentiels.
    long long prevEnd = 0;
    bool first = true;
    for (int i = 0; i < N; ++i) {
        long long start;
        if (first) {
            start = t[i];
            first = false;
        } else {
            start = std::max(t[i], prevEnd);
        }
        const long long end = start + C;
        prevEnd = end;
        retard[i] = end - t[i];
    }

    // 3) Une seule voix rejouée : coupée si la suivante commence avant t[i] + D.
    for (int i = 0; i < N; ++i) {
        if (i + 1 < N && t[i + 1] < t[i] + D) {
            coupe[i] = true;
        }
    }

    long long voixMax = 0;
    long long retardMax = 0;
    long long coupes = 0;

    for (int i = 0; i < N; ++i) {
        if (voix[i] > voixMax) voixMax = voix[i];
        if (retard[i] > retardMax) retardMax = retard[i];
        if (coupe[i]) ++coupes;
    }

    for (int i = 0; i < N; ++i) {
        std::cout << t[i] << ' '
                  << voix[i] << ' '
                  << retard[i] << ' '
                  << (coupe[i] ? "COUPE" : "ENTIER") << '\n';
    }

    std::cout << "VOIX_MAX " << voixMax << '\n';
    std::cout << "RETARD_MAX " << retardMax << '\n';
    std::cout << "COUPES " << coupes << '\n';

    return 0;
}