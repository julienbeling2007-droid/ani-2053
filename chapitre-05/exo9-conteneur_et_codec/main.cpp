#include <iostream>
#include <string>
#include <vector>
#include <utility>

static int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return 0;
}

static std::vector<int> parseBytes(const std::string &s) {
    std::vector<int> b;
    if (s == "-") return b;
    for (std::size_t i = 0; i + 1 < s.size(); i += 2) {
        b.push_back(hexVal(s[i]) * 16 + hexVal(s[i + 1]));
    }
    return b;
}

static std::string containerOf(const std::vector<int> &b) {
    const int n = (int)b.size();

    // 1) MP4 : n >= 12 et b4..b7 = "ftyp"
    if (n >= 12 &&
        b[4] == 0x66 && b[5] == 0x74 && b[6] == 0x79 && b[7] == 0x70) {
        return "MP4";
    }

    // 2) WEBM : n >= 4 et b0..b3 = 1A 45 DF A3
    if (n >= 4 &&
        b[0] == 0x1A && b[1] == 0x45 && b[2] == 0xDF && b[3] == 0xA3) {
        return "WEBM";
    }

    // 3) WAV : n >= 12, "RIFF" puis "WAVE"
    if (n >= 12 &&
        b[0] == 0x52 && b[1] == 0x49 && b[2] == 0x46 && b[3] == 0x46 &&
        b[8] == 0x57 && b[9] == 0x41 && b[10] == 0x56 && b[11] == 0x45) {
        return "WAV";
    }

    // 4) OGG : "OggS", n >= 4
    if (n >= 4 &&
        b[0] == 0x4F && b[1] == 0x67 && b[2] == 0x67 && b[3] == 0x53) {
        return "OGG";
    }

    // 5) FLAC : "fLaC", n >= 4
    if (n >= 4 &&
        b[0] == 0x66 && b[1] == 0x4C && b[2] == 0x61 && b[3] == 0x43) {
        return "FLAC";
    }

    // 6) MP3 : "ID3", n >= 3
    if (n >= 3 &&
        b[0] == 0x49 && b[1] == 0x44 && b[2] == 0x33) {
        return "MP3";
    }

    // 7) MP3 encore : n >= 2, b0 = FF et b1 >= E0
    if (n >= 2 && b[0] == 0xFF && b[1] >= 0xE0) {
        return "MP3";
    }

    return "INCONNU";
}

static std::string codecName(const std::string &code) {
    if (code == "mp4a") return "aac";
    if (code == "Opus" || code == "opus") return "opus";
    if (code == "avc1" || code == "avc3") return "h264";
    if (code == "hvc1" || code == "hev1") return "h265";
    if (code == "vp08") return "vp8";
    if (code == "vp09") return "vp9";
    if (code == "mp4v") return "mpeg4";
    if (code == ".mp3") return "mp3";
    if (code == "twos" || code == "sowt" || code == "lpcm") return "pcm";
    return code; // code inconnu : gardé tel quel
}

static bool readerAccepts(const std::string &code) {
    return code == "mjpa" || code == "jpeg" || code == "MJPG" ||
           code == "avc1" || code == "avc3" ||
           code == "hvc1" || code == "hev1" ||
           code == "av01";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    long long mp4Count = 0;
    long long lisibles = 0;
    long long inconnus = 0;

    for (int i = 0; i < N; ++i) {
        std::string nom;
        std::string octets;
        int P = 0;
        std::cin >> nom >> octets >> P;

        std::vector<std::pair<std::string, std::string>> tracks;
        tracks.reserve((std::size_t)P);
        for (int k = 0; k < P; ++k) {
            std::string type, code;
            std::cin >> type >> code;
            tracks.push_back({type, code});
        }

        const std::vector<int> b = parseBytes(octets);
        const std::string cont = containerOf(b);

        std::cout << nom << ' ' << cont << '\n';

        if (cont == "MP4") {
            ++mp4Count;

            bool firstVideoFound = false;
            bool firstVideoReadable = false;

            for (int k = 0; k < P; ++k) {
                const std::string &type = tracks[(std::size_t)k].first;
                const std::string &code = tracks[(std::size_t)k].second;

                const std::string outType = (type == "vide") ? "VIDEO" : "AUDIO";
                std::cout << nom << " PISTE " << (k + 1) << ' '
                          << outType << ' ' << codecName(code) << '\n';

                if (!firstVideoFound && type == "vide") {
                    firstVideoFound = true;
                    firstVideoReadable = readerAccepts(code);
                }
            }

            if (!firstVideoFound) {
                std::cout << nom << " LECTEUR SANS_IMAGE\n";
            } else if (firstVideoReadable) {
                std::cout << nom << " LECTEUR LISIBLE\n";
                ++lisibles;
            } else {
                std::cout << nom << " LECTEUR ECHEC\n";
            }
        } else if (cont == "INCONNU") {
            ++inconnus;
        }
        // Pour les autres conteneurs : les pistes sont déjà lues, mais ignorées.
    }

    std::cout << "MP4 " << mp4Count << '\n';
    std::cout << "LISIBLES " << lisibles << '\n';
    std::cout << "INCONNUS " << inconnus << '\n';

    return 0;
}