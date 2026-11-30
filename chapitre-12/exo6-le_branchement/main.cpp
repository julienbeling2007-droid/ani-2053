#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string tmp, mode;
    cin >> tmp >> mode; // MODE NAIF/SEPARE
    long long I;
    cin >> tmp >> I; // INTERVALLE I
    string originalPath;
    cin >> tmp >> originalPath; // DOCUMENT chemin

    string currentPath = originalPath;
    long long E = 0;
    bool changed = false;
    bool star = false;
    long long v_total = 0;
    long long a = 0;

    vector<pair<long long, string>> events;
    long long s;
    string quoi;
    while (cin >> s >> quoi) {
        events.push_back({s, quoi});
    }

    long long last_processed = -1;
    size_t i = 0;
    while (i < events.size()) {
        long long S = events[i].first;

        // 1) Traiter les secondes sans événement entre last_processed+1 et S-1
        long long start = last_processed + 1;
        if (start <= S - 1) {
            long long first_tick = max(start, 1LL);
            if (first_tick <= S - 1) {
                long long num_ticks = (S - 1) - first_tick + 1;
                if (num_ticks > 0) {
                    if (!changed) {
                        E += num_ticks;
                    } else {
                        if (E >= I) {
                            // AUTO au premier tick
                            long long tick_s = first_tick;
                            string backup = currentPath + ".auto";
                            cout << tick_s << " AUTO " << backup << " " << v_total << "\n";
                            changed = false;
                            E = 0;
                            if (mode == "NAIF") {
                                currentPath = backup;
                                star = false;
                            }
                            long long rem = num_ticks - 1;
                            E = rem;
                        } else {
                            long long need = I - E;
                            if (need <= num_ticks) {
                                long long tick_s = first_tick + (need - 1);
                                string backup = currentPath + ".auto";
                                cout << tick_s << " AUTO " << backup << " " << v_total << "\n";
                                changed = false;
                                E = 0;
                                if (mode == "NAIF") {
                                    currentPath = backup;
                                    star = false;
                                }
                                long long rem = num_ticks - need;
                                E = rem;
                            } else {
                                E += num_ticks;
                            }
                        }
                    }
                }
            }
        }

        // 2) Traiter les événements de la seconde S
        while (i < events.size() && events[i].first == S) {
            string q = events[i].second;
            if (q == "CHANGE") {
                v_total++;
                changed = true;
                star = true;
            } else if (q == "CTRL_S") {
                cout << S << " MANUEL " << currentPath << " " << v_total << "\n";
                star = false;
                changed = false;
                E = 0;
                if (currentPath == originalPath) {
                    a = v_total;
                }
            } else if (q == "FIN") {
                cout << "FIN " << S << "\n";
                cout << "CHEMIN_COURANT " << currentPath << "\n";
                cout << "ETOILE " << (star ? "OUI" : "NON") << "\n";
                cout << "DOCUMENT " << a << " SUR " << v_total << "\n";
                cout << "HORS_DOCUMENT " << (v_total - a) << "\n";
                return 0;
            }
            i++;
        }

        // 3) Tick de la seconde S (si S >= 1 et pas de FIN)
        if (S >= 1) {
            E += 1;
            if (changed && E >= I) {
                string backup = currentPath + ".auto";
                cout << S << " AUTO " << backup << " " << v_total << "\n";
                changed = false;
                E = 0;
                if (mode == "NAIF") {
                    currentPath = backup;
                    star = false;
                }
            }
        }

        last_processed = S;
    }

    return 0;
}