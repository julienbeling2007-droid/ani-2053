#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <algorithm>

using namespace std;

// Une correction fusionnée
struct Correction {
    string nom;
    int place;    // indice de la première note gardée (1-based)
    int valeur;   // plus grande valeur parmi ses notes
    int cout;
};

int main() {
    // --- 1. Lecture et filtrage --------------------------------
    int notes = 0;
    int nbHesitations = 0, nbQuestions = 0, nbContournements = 0;
    int nbNonEssayes = 0, nbAbandons = 0, nbAnnulations = 0;
    string premiereAnnulation;
    vector<string> abandons;              // noms des ABANDON, ordre du temps

    map<string, Correction> corrections;  // nom -> correction
    vector<string> ordre;                 // noms dans l'ordre de la 1ʳᵉ note

    string ligne;
    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        istringstream iss(ligne);
        string heure, genre, nom;
        int secondes, valeur, cout;
        if (!(iss >> heure >> genre >> secondes >> valeur >> cout >> nom))
            continue;                       // ligne vide ou invalide

        // Filtre : hésitation de moins de 3 secondes -> oubliée
        if (genre == "HESITATION" && secondes < 3) continue;

        // Note gardée : on incrémente les compteurs
        notes++;
        if      (genre == "HESITATION")    nbHesitations++;
        else if (genre == "QUESTION")      nbQuestions++;
        else if (genre == "CONTOURNEMENT") nbContournements++;
        else if (genre == "NON_ESSAYE")    nbNonEssayes++;
        else if (genre == "ABANDON")       { nbAbandons++; abandons.push_back(nom); }
        else if (genre == "ANNULATION")    {
            nbAnnulations++;
            if (premiereAnnulation.empty()) premiereAnnulation = heure;
        }

        // Fusion dans la table des corrections
        auto it = corrections.find(nom);
        if (it == corrections.end()) {
            // Nouvelle correction : elle prend la place de cette note
            corrections[nom] = {nom, notes, valeur, cout};
            ordre.push_back(nom);
        } else {
            // Déjà vue : on garde la plus grande valeur
            it->second.valeur = max(it->second.valeur, valeur);
        }
    }

    // --- 2. Répartition JOUR_MEME / ENSUITE --------------------
    vector<Correction> jourMeme, ensuite;
    for (const string& n : ordre) {        // ordre = ordre de place
        const Correction& c = corrections[n];
        if (c.cout <= 5) jourMeme.push_back(c);
        else             ensuite.push_back(c);
    }

    // Tri de ENSUITE : valeur desc, coût asc, place asc
    sort(ensuite.begin(), ensuite.end(),
         [](const Correction& a, const Correction& b) {
             if (a.valeur != b.valeur) return a.valeur > b.valeur;
             if (a.cout   != b.cout)   return a.cout   < b.cout;
             return a.place < b.place;
         });

    // --- 3. Affichage des onze lignes ---------------------------
    cout << "NOTES "               << notes              << '\n';
    cout << "HESITATIONS "         << nbHesitations      << '\n';
    cout << "QUESTIONS "           << nbQuestions        << '\n';
    cout << "CONTOURNEMENTS "      << nbContournements   << '\n';
    cout << "NON_ESSAYES "         << nbNonEssayes       << '\n';
    cout << "ABANDONS "            << nbAbandons         << '\n';
    cout << "ANNULATIONS "         << nbAnnulations      << '\n';
    cout << "PREMIERE_ANNULATION "
         << (premiereAnnulation.empty() ? "AUCUNE" : premiereAnnulation) << '\n';

    cout << "LE_PLUS_GRAVE";
    if (abandons.empty()) cout << " AUCUN";
    else for (const string& a : abandons) cout << " " << a;
    cout << '\n';

    cout << "JOUR_MEME";
    if (jourMeme.empty()) cout << " AUCUN";
    else for (const Correction& c : jourMeme) cout << " " << c.nom;
    cout << '\n';

    cout << "ENSUITE";
    if (ensuite.empty()) cout << " AUCUN";
    else for (const Correction& c : ensuite) cout << " " << c.nom;
    cout << '\n';

    return 0;
}