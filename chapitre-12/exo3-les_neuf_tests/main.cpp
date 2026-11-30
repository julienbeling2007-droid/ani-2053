#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

struct Composant {
    long long I = 60;
    long long E = 0;
    bool change = false;

    // Fautes
    bool SANS_SALETE = false;
    bool DEPUIS_MODIF = false;
    bool SAVED_GARDE_TEMPS = false;
    bool SAVED_GARDE_SALETE = false;
    bool STRICT = false;
    bool ZERO_IGNORE = false;
    bool NEGATIF_COMPTE = false;
    bool SECOURS_FIXE = false;
    bool SECOURS_EST_DOC = false;
    bool SANS_NOM_VIDE = false;

    void Touch() {
        change = true;
        if (DEPUIS_MODIF) E = 0;
    }

    bool Tick(long long d) {
        if (ZERO_IGNORE) {
            if (d <= 0) return false;
        }
        if (d > 0) {
            E += d;
        } else if (NEGATIF_COMPTE) {
            E += d;
        }
        bool salete = SANS_SALETE ? true : change;
        if (STRICT) return salete && E > I;
        return salete && E >= I;
    }

    void Saved() {
        if (!SAVED_GARDE_SALETE) change = false;
        if (!SAVED_GARDE_TEMPS) E = 0;
    }

    std::string Secours(const std::string& doc) const {
        if (SECOURS_FIXE) return "secours.nkref.auto";
        if (SECOURS_EST_DOC) return doc;
        if (SANS_NOM_VIDE && doc.empty()) return "";
        if (doc.empty()) return "planche-sans-nom.nkref.auto";
        return doc + ".auto";
    }
};

// Applique une liste de fautes
void appliquerFautes(Composant& c, const std::vector<std::string>& fautes) {
    for (const auto& f : fautes) {
        if (f == "SANS_SALETE") c.SANS_SALETE = true;
        else if (f == "DEPUIS_MODIF") c.DEPUIS_MODIF = true;
        else if (f == "SAVED_GARDE_TEMPS") c.SAVED_GARDE_TEMPS = true;
        else if (f == "SAVED_GARDE_SALETE") c.SAVED_GARDE_SALETE = true;
        else if (f == "STRICT") c.STRICT = true;
        else if (f == "ZERO_IGNORE") c.ZERO_IGNORE = true;
        else if (f == "NEGATIF_COMPTE") c.NEGATIF_COMPTE = true;
        else if (f == "SECOURS_FIXE") c.SECOURS_FIXE = true;
        else if (f == "SECOURS_EST_DOC") c.SECOURS_EST_DOC = true;
        else if (f == "SANS_NOM_VIDE") c.SANS_NOM_VIDE = true;
    }
}

// Renvoie la liste (croissante) des tests qui échouent
std::vector<int> testsQuiEchouent(const Composant& base) {
    std::vector<int> echecs;

    // Test 1
    {
        Composant c = base; c.I = 60;
        bool ok = true;
        for (int i = 0; i < 3600; ++i) if (c.Tick(1)) { ok = false; break; }
        if (!ok) echecs.push_back(1);
    }

    // Tests 2 et 3 sur le même composant
    {
        Composant c = base; c.I = 60;
        c.Touch();
        bool ok2 = true;
        for (int i = 0; i < 59; ++i) if (c.Tick(1)) { ok2 = false; break; }
        if (!ok2) echecs.push_back(2);

        bool ok3 = c.Tick(1); // 60e appel
        if (!ok3) echecs.push_back(3);
    }

    // Tests 4 et 5 sur le même composant
    {
        Composant c = base; c.I = 60;
        c.Touch();
        for (int i = 0; i < 60; ++i) c.Tick(1);
        c.Saved();
        bool ok4 = true;
        for (int i = 0; i < 120; ++i) if (c.Tick(1)) { ok4 = false; break; }
        if (!ok4) echecs.push_back(4);

        c.Touch();
        bool ok5 = c.Tick(0);
        if (!ok5) echecs.push_back(5);
    }

    // Test 6
    {
        Composant c = base; c.I = 10;
        c.Touch();
        c.Saved();
        bool ok = true;
        for (int i = 0; i < 100; ++i) if (c.Tick(1)) { ok = false; break; }
        if (!ok) echecs.push_back(6);
    }

    // Test 7
    {
        Composant c = base;
        std::string doc = "D:/planches/personnages.nkref";
        if (c.Secours(doc) == doc) echecs.push_back(7);
    }

    // Test 8
    {
        Composant c = base;
        std::string doc = "D:/planches/personnages.nkref";
        std::string r = c.Secours(doc);
        if (r.size() < doc.size() || r.compare(0, doc.size(), doc) != 0)
            echecs.push_back(8);
    }

    // Test 9
    {
        Composant c = base;
        if (c.Secours("").empty()) echecs.push_back(9);
    }

    return echecs;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string ligne;
    int detectes = 0, nonDetectes = 0;
    std::vector<std::string> angleMort;

    while (std::getline(std::cin, ligne)) {
        if (ligne.empty()) continue;
        std::istringstream iss(ligne);
        std::string nom;
        iss >> nom;
        std::vector<std::string> fautes;
        std::string f;
        while (iss >> f) fautes.push_back(f);

        bool sain = (fautes.size() == 1 && fautes[0] == "AUCUN");

        Composant c;
        if (!sain) appliquerFautes(c, fautes);

        std::vector<int> echecs = testsQuiEchouent(c);

        if (echecs.empty()) {
            std::cout << nom << " PASSE\n";
        } else {
            std::cout << nom << " ECHOUE";
            for (int t : echecs) std::cout << ' ' << t;
            std::cout << '\n';
        }

        if (!sain) {
            if (echecs.empty()) {
                ++nonDetectes;
                angleMort.push_back(nom);
            } else {
                ++detectes;
            }
        }
    }

    std::cout << "DETECTES " << detectes << '\n';
    std::cout << "NON_DETECTES " << nonDetectes << '\n';
    std::cout << "ANGLE_MORT";
    if (angleMort.empty()) std::cout << " AUCUN";
    else for (const auto& a : angleMort) std::cout << ' ' << a;
    std::cout << '\n';

    return 0;
}