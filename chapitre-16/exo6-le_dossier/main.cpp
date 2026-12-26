#include <iostream>
#include <string>
#include <vector>
#include <cctype>   // tolower

using namespace std;

// Un fichier du dossier : son chemin relatif et son nombre de lignes
struct Fichier {
    string chemin;
    int lignes;
};

// --- Petites fonctions utilitaires -------------------------------

// Vrai si la chaîne s termine par "fin"
bool seTerminePar(const string& s, const string& fin) {
    if (s.size() < fin.size()) return false;
    return s.compare(s.size() - fin.size(), fin.size(), fin) == 0;
}

// Vrai si la chaîne commence par "debut"
bool commencePar(const string& s, const string& debut) {
    if (s.size() < debut.size()) return false;
    return s.compare(0, debut.size(), debut) == 0;
}

// Retourne une copie de la chaîne en minuscules
string enMinuscules(string s) {
    for (char& c : s) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// Nombre de lignes d un fichier à la racine, ou -1 s il est absent
int lignesFichierRacine(const vector<Fichier>& fichiers, const string& nom) {
    for (const Fichier& f : fichiers) {
        if (f.chemin == nom) return f.lignes;
    }
    return -1;
}

// Vrai si un fichier de ce chemin exact existe dans le dossier
bool cheminPresent(const vector<Fichier>& fichiers, const string& chemin) {
    for (const Fichier& f : fichiers) {
        if (f.chemin == chemin) return true;
    }
    return false;
}

// Vrai si le fichier est rangé sous un dossier nommé "src"
// (à la racine ou à n importe quelle profondeur)
bool estDansDossierSrc(const string& chemin) {
    if (commencePar(chemin, "src/")) return true;
    return chemin.find("/src/") != string::npos;
}

// Vrai si le fichier est un code source à retirer
bool estSource(const string& chemin) {
    // On isole le nom du fichier (après le dernier /)
    size_t pos = chemin.find_last_of('/');
    string nom = (pos == string::npos) ? chemin : chemin.substr(pos + 1);

    if (seTerminePar(nom, ".cpp")) return true;
    if (seTerminePar(nom, ".h"))   return true;
    if (seTerminePar(nom, ".hpp")) return true;
    if (seTerminePar(nom, ".inl")) return true;

    return estDansDossierSrc(chemin);
}

// --- Programme principal -----------------------------------------

int main() {
    // 1. Lire la liste des fichiers du dossier
    int n;
    if (!(cin >> n)) return 0;
    cin.ignore(10000, '\n');

    vector<Fichier> fichiers(n);
    for (int i = 0; i < n; i++) {
        string ligne;
        getline(cin, ligne);
        // Format : "chemin lignes" -> on coupe au dernier espace
        size_t pos = ligne.rfind(' ');
        fichiers[i].chemin = ligne.substr(0, pos);
        fichiers[i].lignes = stoi(ligne.substr(pos + 1));
    }

    // 2. Lire la liste des besoins
    int m;
    cin >> m;
    cin.ignore(10000, '\n');

    vector<string> besoins(m);
    for (int i = 0; i < m; i++) {
        getline(cin, besoins[i]);
    }

    // 3. Le programme : premier .exe à la racine
    string exe;
    for (const Fichier& f : fichiers) {
        if (f.chemin.find('/') == string::npos && seTerminePar(f.chemin, ".exe")) {
            exe = f.chemin;
            break;
        }
    }

    string ligneProgramme;
    bool programmeOk = false;

    if (exe.empty()) {
        ligneProgramme = "PROGRAMME MANQUE";
    } else {
        string exeMin = enMinuscules(exe);
        if (exe == "a.exe" || exeMin.find("debug") != string::npos) {
            ligneProgramme = "PROGRAMME DOUTEUX " + exe;
        } else {
            ligneProgramme = "PROGRAMME OK " + exe;
            programmeOk = true;
        }
    }

    // 4. Les besoins : comparer les chemins exactement
    vector<string> absents;
    for (const string& b : besoins) {
        if (!cheminPresent(fichiers, b)) absents.push_back(b);
    }

    string ligneBesoins = "BESOINS OK";
    if (!absents.empty()) {
        ligneBesoins = "BESOINS MANQUE";
        for (const string& a : absents) ligneBesoins += " " + a;
    }

    // 5. L exemple : au moins un fichier sous exemples/
    bool exempleOk = false;
    for (const Fichier& f : fichiers) {
        if (commencePar(f.chemin, "exemples/") && !seTerminePar(f.chemin, "/")) {
            exempleOk = true;
            break;
        }
    }
    string ligneExemple = exempleOk ? "EXEMPLE OK" : "EXEMPLE MANQUE";

    // 6. Le mode d emploi : LISEZMOI.txt à la racine
    int lisezmoi = lignesFichierRacine(fichiers, "LISEZMOI.txt");
    string ligneMode;
    bool modeOk = false;
    if (lisezmoi <= 0) {
        ligneMode = "MODE_D_EMPLOI MANQUE";
    } else if (lisezmoi > 11) {
        ligneMode = "MODE_D_EMPLOI TROP_LONG";
    } else {
        ligneMode = "MODE_D_EMPLOI OK";
        modeOk = true;
    }

    // 7. MANQUES.txt et CONTACT.txt à la racine (au moins une ligne)
    int manques = lignesFichierRacine(fichiers, "MANQUES.txt");
    bool manquesOk = manques >= 1;
    string ligneManques = manquesOk ? "MANQUES OK" : "MANQUES MANQUE";

    int contact = lignesFichierRacine(fichiers, "CONTACT.txt");
    bool contactOk = contact >= 1;
    string ligneContact = contactOk ? "CONTACT OK" : "CONTACT MANQUE";

    // 8. Les sources à retirer (dans l ordre de l entrée)
    vector<string> sources;
    for (const Fichier& f : fichiers) {
        if (estSource(f.chemin)) sources.push_back(f.chemin);
    }

    string ligneSources = "SOURCES " + to_string(sources.size());
    string ligneARetirer = "A_RETIRER AUCUN";
    if (!sources.empty()) {
        ligneARetirer = "A_RETIRER";
        for (const string& s : sources) ligneARetirer += " " + s;
    }

    // 9. Verdict final
    bool livrable = programmeOk
                 && absents.empty()
                 && exempleOk
                 && modeOk
                 && manquesOk
                 && contactOk
                 && sources.empty();

    string ligneVerdict = livrable ? "VERDICT LIVRABLE" : "VERDICT A_REPRENDRE";

    // --- Affichage des neuf lignes, dans l ordre exact -----------
    cout << ligneProgramme << '\n';
    cout << ligneBesoins   << '\n';
    cout << ligneExemple   << '\n';
    cout << ligneMode      << '\n';
    cout << ligneManques   << '\n';
    cout << ligneContact   << '\n';
    cout << ligneSources   << '\n';
    cout << ligneARetirer  << '\n';
    cout << ligneVerdict   << '\n';

    return 0;
}