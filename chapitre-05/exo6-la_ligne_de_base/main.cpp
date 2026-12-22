#include <iostream>
#include <string>
#include <unordered_map>
#include <climits>

struct Glyph {
    long long avance;
    long long x0, y0;
    long long x1, y1;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int G = 0;
    if (!(std::cin >> G)) return 0;

    std::unordered_map<char, Glyph> glyphs;
    for (int i = 0; i < G; ++i) {
        char c;
        Glyph g;
        std::cin >> c >> g.avance >> g.x0 >> g.y0 >> g.x1 >> g.y1;
        glyphs[c] = g;
    }

    int K = 0;
    if (!(std::cin >> K)) return 0;

    std::unordered_map<std::string, long long> kern;
    for (int i = 0; i < K; ++i) {
        std::string ab;
        long long k;
        std::cin >> ab >> k;
        kern[ab] = k;
    }

    std::string texte;
    long long ox = 0, oy = 0;
    if (!(std::cin >> texte >> ox >> oy)) return 0;

    long long x = ox;
    long long absents = 0;

    bool hasBox = false;
    long long minx = 0, miny = 0, maxx = 0, maxy = 0;

    for (std::size_t i = 0; i < texte.size(); ++i) {
        const char c = texte[i];
        auto it = glyphs.find(c);

        if (it == glyphs.end()) {
            std::cout << c << " ABSENT\n";
            ++absents;
            continue;
        }

        const Glyph &g = it->second;
        std::cout << c << ' ' << x << '\n';

        if (g.x1 > g.x0 && g.y1 > g.y0) {
            const long long rx0 = x + g.x0;
            const long long ry0 = oy + g.y0;
            const long long rx1 = x + g.x1;
            const long long ry1 = oy + g.y1;

            if (!hasBox) {
                hasBox = true;
                minx = rx0;
                miny = ry0;
                maxx = rx1;
                maxy = ry1;
            } else {
                if (rx0 < minx) minx = rx0;
                if (ry0 < miny) miny = ry0;
                if (rx1 > maxx) maxx = rx1;
                if (ry1 > maxy) maxy = ry1;
            }
        }

        x += g.avance;

        if (i + 1 < texte.size()) {
            std::string pair;
            pair.push_back(c);
            pair.push_back(texte[i + 1]);
            auto kt = kern.find(pair);
            if (kt != kern.end()) {
                x += kt->second;
            }
        }
    }

    std::cout << "CURSEUR " << x << '\n';

    if (!hasBox) {
        std::cout << "BOITE AUCUNE\n";
        std::cout << "MONTE 0\n";
        std::cout << "DESCEND 0\n";
        std::cout << "ECRAN RIEN\n";
    } else {
        std::cout << "BOITE " << minx << ' ' << miny << ' '
                  << maxx << ' ' << maxy << '\n';

        const long long monte = (miny < oy) ? (oy - miny) : 0;
        const long long descend = (maxy > oy) ? (maxy - oy) : 0;

        std::cout << "MONTE " << monte << '\n';
        std::cout << "DESCEND " << descend << '\n';

        if (maxy <= 0) {
            std::cout << "ECRAN HORS\n";
        } else if (miny < 0) {
            std::cout << "ECRAN COUPE\n";
        } else {
            std::cout << "ECRAN VISIBLE\n";
        }
    }

    std::cout << "ABSENTS " << absents << '\n';

    return 0;
}