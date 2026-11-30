#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string nom, kw1, d, kw2, b, kw3, v;
    int proposes = 0, effaces = 0, lectureSeule = 0;

    // 7 tokens par ligne : nom DOC d SECOURS b VERROU v
    while (std::cin >> nom >> kw1 >> d >> kw2 >> b >> kw3 >> v) {

        if (v == "PRIS") {
            std::cout << nom << " LECTURE_SEULE\n";
            ++lectureSeule;

        } else if (b == "-") {
            // Pas de secours
            if (d == "-")
                std::cout << nom << " PLANCHE_VIDE\n";
            else
                std::cout << nom << " OUVRIR_DOCUMENT\n";

        } else if (d == "-") {
            // Secours existe, document non
            std::cout << nom << " PROPOSER SANS_NOM\n";
            ++proposes;

        } else {
            long long dd = std::stoll(d);
            long long bb = std::stoll(b);

            if (bb <= dd) {
                // Secours périmé (écrit en même temps ou avant)
                std::cout << nom << " EFFACER_SECOURS\n";
                ++effaces;
            } else {
                // Secours plus récent : proposer avec avance en M:SS
                long long diff = bb - dd;
                long long min = diff / 60;
                long long sec = diff % 60;
                std::cout << nom << " PROPOSER " << min << ":";
                if (sec < 10) std::cout << '0';
                std::cout << sec << "\n";
                ++proposes;
            }
        }
    }

    std::cout << "PROPOSES " << proposes << "\n";
    std::cout << "EFFACES " << effaces << "\n";
    std::cout << "LECTURE_SEULE " << lectureSeule << "\n";

    return 0;
}