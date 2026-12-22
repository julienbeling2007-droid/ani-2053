#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Format {
    long long bpp;
    bool color;
    bool alpha;
    bool flt;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long w, h;
    if (!(std::cin >> w >> h)) return 0;
    int N;
    if (!(std::cin >> N)) return 0;

    std::unordered_map<std::string, Format> formats = {
        {"GRAY8", {1, false, false, false}},
        {"GRAY_A16", {2, false, true, false}},
        {"RGB24", {3, true, false, false}},
        {"RGBA32", {4, true, true, false}},
        {"RGB96F", {12, true, false, true}},
        {"RGBA128F", {16, true, true, true}},
    };

    long long pixels = w * h;
    long long total = 0;
    long long sansPert = 0;
    long long refuses = 0;

    for (int i = 0; i < N; ++i) {
        std::string src, dst;
        std::cin >> src >> dst;
        auto itS = formats.find(src);
        auto itD = formats.find(dst);
        if (itS == formats.end() || itD == formats.end()) {
            std::cout << src << " " << dst << " REFUSE\n";
            ++refuses;
            continue;
        }
        const Format &s = itS->second;
        const Format &d = itD->second;
        long long bytesS = pixels * s.bpp;
        long long bytesD = pixels * d.bpp;

        std::string pert;
        if (s.alpha && !d.alpha) pert += "TRANSPARENCE";
        if (s.color && !d.color) {
            if (!pert.empty()) pert += "+";
            pert += "COULEUR";
        }
        if (s.flt && !d.flt) {
            if (!pert.empty()) pert += "+";
            pert += "ETENDUE";
        }
        if (pert.empty()) pert = "AUCUNE";

        std::cout << src << " " << dst << " " << bytesS << " " << bytesD << " " << pert << "\n";
        total += bytesD;
        if (pert == "AUCUNE") ++sansPert;
    }

    std::cout << "TOTAL " << total << "\n";
    std::cout << "SANS_PERTE " << sansPert << "\n";
    std::cout << "REFUSES " << refuses << "\n";
    return 0;
}