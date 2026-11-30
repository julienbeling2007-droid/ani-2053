#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string token;
    int avant, apres;
    cin >> token >> avant >> apres;      // AVERTISSEMENTS avant apres

    int total, echecs;
    cin >> token >> total >> echecs;     // TESTS total echecs

    int h, w;
    cin >> token >> h >> w;              // CAPTURES h w
    cin.ignore();                        // consomme le retour à la ligne

    vector<string> before(h), after(h);
    for (int i = 0; i < h; ++i) {
        getline(cin, before[i]);
        if (!before[i].empty() && before[i].back() == '\r') before[i].pop_back();
    }
    for (int i = 0; i < h; ++i) {
        getline(cin, after[i]);
        if (!after[i].empty() && after[i].back() == '\r') after[i].pop_back();
    }

    string usageType;
    cin >> token >> usageType;           // USAGE RAS ou PLAINTE

    int cost = 0;
    bool failed = false;
    int failedAt = -1;

    // 1. COMPILATION (30 s)
    if (!failed) {
        if (apres <= avant) {
            cout << "1 COMPILATION OK\n";
        } else {
            cout << "1 COMPILATION ECHEC +" << (apres - avant) << "\n";
            failed = true;
            failedAt = 1;
        }
        cost += 30;
    } else {
        cout << "1 COMPILATION NON_JOUEE\n";
    }

    // 2. TESTS (60 s)
    if (!failed) {
        if (total == 0) {
            cout << "2 TESTS ECHEC AUCUN_TEST\n";
            failed = true;
            failedAt = 2;
        } else if (echecs > 0) {
            cout << "2 TESTS ECHEC " << echecs << "\n";
            failed = true;
            failedAt = 2;
        } else {
            cout << "2 TESTS OK " << total << "\n";
        }
        cost += 60;
    } else {
        cout << "2 TESTS NON_JOUEE\n";
    }

    // 3. CAPTURES (180 s)
    if (!failed) {
        int diffCount = 0;
        int firstL = -1, firstC = -1;
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                if (before[i][j] != after[i][j]) {
                    ++diffCount;
                    if (firstL == -1) {
                        firstL = i + 1;
                        firstC = j + 1;
                    }
                }
            }
        }
        if (diffCount == 0) {
            cout << "3 CAPTURES OK\n";
        } else {
            cout << "3 CAPTURES ECHEC " << diffCount << " "
                 << firstL << " " << firstC << "\n";
            failed = true;
            failedAt = 3;
        }
        cost += 180;
    } else {
        cout << "3 CAPTURES NON_JOUEE\n";
    }

    // 4. USAGE (600 s)
    if (!failed) {
        if (usageType == "RAS") {
            cout << "4 USAGE OK\n";
        } else {
            cout << "4 USAGE ECHEC\n";
            failed = true;
            failedAt = 4;
        }
        cost += 600;
    } else {
        cout << "4 USAGE NON_JOUEE\n";
    }

    cout << "COUT " << cost << "\n";
    if (failed) {
        cout << "VERDICT CASSE " << failedAt << "\n";
    } else {
        cout << "VERDICT RIEN_CASSE\n";
    }

    return 0;
}