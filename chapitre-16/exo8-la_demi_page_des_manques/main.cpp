#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cstdint>

using namespace std;

// --- Décodage UTF-8 ----------------------------------------------
static vector<uint32_t> decodeUTF8(const string& s) {
    vector<uint32_t> res;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        uint32_t cp;
        int extra;
        if (c < 0x80) { cp = c; extra = 0; }
        else if ((c >> 5) == 0x6) { cp = c & 0x1Fu; extra = 1; }
        else if ((c >> 4) == 0xE) { cp = c & 0x0Fu; extra = 2; }
        else if ((c >> 3) == 0x1E) { cp = c & 0x07u; extra = 3; }
        else { cp = 0xFFFDu; extra = 0; }
        i++;
        for (int k = 0; k < extra && i < s.size(); k++, i++) {
            cp = (cp << 6) | (static_cast<unsigned char>(s[i]) & 0x3Fu);
        }
        res.push_back(cp);
    }
    return res;
}

// --- Encodage UTF-8 d'un point de code --------------------------
static string encodeUTF8(uint32_t cp) {
    string s;
    if (cp < 0x80) {
        s += static_cast<char>(cp);
    } else if (cp < 0x800) {
        s += static_cast<char>(0xC0 | (cp >> 6));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        s += static_cast<char>(0xE0 | (cp >> 12));
        s += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    } else {
        s += static_cast<char>(0xF0 | (cp >> 18));
        s += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
        s += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    }
    return s;
}

// --- Un caractère est-il une lettre ou un chiffre ? -------------
static bool estLettreOuChiffre(uint32_t cp) {
    if (cp >= '0' && cp <= '9') return true;
    if (cp >= 'A' && cp <= 'Z') return true;
    if (cp >= 'a' && cp <= 'z') return true;
    // Lettres accentuées : Latin-1 (sauf × et ÷) et Latin Extended-A
    if (cp >= 0x00C0 && cp <= 0x00FF && cp != 0x00D7 && cp != 0x00F7) return true;
    if (cp >= 0x0100 && cp <= 0x017F) return true;
    return false;
}

// --- Minuscule ASCII seulement -----------------------------------
static uint32_t enMinuscule(uint32_t cp) {
    if (cp >= 'A' && cp <= 'Z') return cp + 32;
    return cp;
}

// --- Découpe une ligne en mots -----------------------------------
static vector<string> extraireMots(const string& ligne) {
    vector<string> mots;
    vector<uint32_t> cps = decodeUTF8(ligne);
    string courant;
    for (uint32_t cp : cps) {
        if (estLettreOuChiffre(cp)) {
            courant += encodeUTF8(enMinuscule(cp));
        } else {
            if (!courant.empty()) {
                mots.push_back(courant);
                courant.clear();
            }
        }
    }
    if (!courant.empty()) mots.push_back(courant);
    return mots;
}

// --- Une année à quatre chiffres commençant par 20 ? ------------
static bool estAnnee(const string& mot) {
    if (mot.size() != 4) return false;
    if (mot[0] != '2' || mot[1] != '0') return false;
    for (char c : mot) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int main() {
    unordered_set<string> excuses = {
        "désolé", "désolée", "désolés", "malheureusement",
        "pardon", "excusez", "hélas"
    };
    unordered_set<string> promesses = {
        "bientôt", "prochaine", "prochainement", "futur",
        "future", "ultérieurement"
    };
    unordered_set<string> jargons = {
        "texture", "sérialiser", "sérialisation", "importer",
        "instance", "compiler", "pointeur", "mémoire",
        "bibliothèque", "shader"
    };

    string ligne;
    int numero = 0;
    int nbExcuses = 0, nbPromesses = 0, nbJargons = 0;

    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();

        // Ligne vide ou faite d'espaces : ignorée
        bool vide = true;
        for (char c : ligne) {
            if (c != ' ') { vide = false; break; }
        }
        if (vide) continue;

        numero++;

        vector<string> mots = extraireMots(ligne);
        bool aExcuse = false, aPromesse = false, aJargon = false;

        for (const string& mot : mots) {
            if (excuses.count(mot)) aExcuse = true;
            if (promesses.count(mot) || estAnnee(mot)) aPromesse = true;
            if (jargons.count(mot)) aJargon = true;
        }

        cout << numero;
        if (!aExcuse && !aPromesse && !aJargon) {
            cout << " OK";
        } else {
            if (aExcuse) cout << " EXCUSE";
            if (aPromesse) cout << " PROMESSE";
            if (aJargon) cout << " JARGON";
        }
        cout << '\n';

        if (aExcuse) nbExcuses++;
        if (aPromesse) nbPromesses++;
        if (aJargon) nbJargons++;
    }

    bool tropLong = numero > 20;

    cout << "LIGNES " << numero << '\n';
    cout << "EXCUSES " << nbExcuses << '\n';
    cout << "PROMESSES " << nbPromesses << '\n';
    cout << "JARGONS " << nbJargons << '\n';
    cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n';

    string verdict;
    if (numero == 0) {
        verdict = "VIDE";
    } else if (nbExcuses == 0 && nbPromesses == 0 && nbJargons == 0 && !tropLong) {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }
    cout << "VERDICT " << verdict << '\n';

    return 0;
}