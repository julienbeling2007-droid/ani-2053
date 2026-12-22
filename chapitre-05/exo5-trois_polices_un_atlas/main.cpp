#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Group {
    std::string name;
    long long n;
    long long w;
    long long h;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long P = 0, L = 0;
    if (!(std::cin >> P >> L)) return 0;

    int G = 0;
    if (!(std::cin >> G)) return 0;

    if (G == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Group> groups(G);
    long long need = 0;
    long long occupe = 0;

    for (int i = 0; i < G; ++i) {
        std::cin >> groups[i].name >> groups[i].n >> groups[i].w >> groups[i].h;
        need += groups[i].n * (groups[i].w + P) * (groups[i].h + P);
        occupe += groups[i].n * groups[i].w * groups[i].h;
    }

    long long W = (L == 0 ? 512 : L);
    if (L == 0) {
        while (W * W < 2 * need && W < 4096) {
            W *= 2;
        }
    }
    long long H = W;

    std::vector<long long> firstX(G), firstY(G), lastX(G), lastY(G);
    std::vector<char> hasFirst(G);

    auto tryPack = [&]() -> bool {
        std::fill(hasFirst.begin(), hasFirst.end(), 0);

        long long x = P;
        long long y = P;
        long long e = 0;

        for (int gi = 0; gi < G; ++gi) {
            const Group &g = groups[gi];
            for (long long k = 0; k < g.n; ++k) {
                const long long rw = g.w + P;
                const long long rh = g.h + P;

                if (x + rw > W - P) {
                    x = P;
                    y = y + e + P;
                    e = 0;
                    if (x + rw > W - P) return false;
                }

                if (y + rh > H - P) return false;

                if (!hasFirst[gi]) {
                    firstX[gi] = x;
                    firstY[gi] = y;
                    hasFirst[gi] = 1;
                }
                lastX[gi] = x;
                lastY[gi] = y;

                x += rw;
                if (rh > e) e = rh;
            }
        }
        return true;
    };

    bool success = false;
    int successAttempt = 0;

    for (int attempt = 1; attempt <= 8; ++attempt) {
        if (tryPack()) {
            success = true;
            successAttempt = attempt;
            break;
        }
        if (attempt < 8) {
            if (W == H) {
                W *= 2;
            } else {
                H = W;
            }
        }
    }

    if (!success) {
        std::cout << "ESSAIS 8\n";
        std::cout << "ECHEC\n";
        return 0;
    }

    std::cout << "ESSAIS " << successAttempt << '\n';
    std::cout << "TEXTURE " << W << ' ' << H << '\n';

    for (int i = 0; i < G; ++i) {
        std::cout << groups[i].name << ' '
                  << firstX[i] << ' ' << firstY[i] << ' '
                  << lastX[i] << ' ' << lastY[i] << '\n';
    }

    const long long total = W * H;
    const long long perdu = (total - occupe) * 100 / total;

    std::cout << "OCCUPE " << occupe << '\n';
    std::cout << "PERDU " << perdu << '\n';

    return 0;
}