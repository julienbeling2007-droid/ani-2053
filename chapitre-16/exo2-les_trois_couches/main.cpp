
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Ligne
{
    string type;
    string a;
    string b;
};

int main()
{
    unordered_map<string, int> couches;
    vector<Ligne> lignes;

    int compteur[4] = {0, 0, 0, 0};

    string commande;

    // 1. Lire toute l'entrée
    while (cin >> commande)
    {
        if (commande == "COMPOSANT")
        {
            string nom;
            int couche;

            cin >> nom >> couche;

            couches[nom] = couche;
            compteur[couche]++;
        }
        else if (commande == "UTILISE")
        {
            string a, b;
            cin >> a >> b;

            lignes.push_back({"UTILISE", a, b});
        }
        else if (commande == "TESTE")
        {
            string a, mot;
            cin >> a >> mot;

            lignes.push_back({"TESTE", a, mot});
        }
    }

    // 2. Vérifier les lignes et calculer les statistiques
    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaSignales;

    for (const Ligne& ligne : lignes)
    {
        string verdict;

        if (ligne.type == "UTILISE")
        {
            if (couches.find(ligne.a) == couches.end() ||
                couches.find(ligne.b) == couches.end())
            {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (couches[ligne.a] < couches[ligne.b])
            {
                verdict = "MONTEE";
                montees++;

                if (dejaSignales.insert(ligne.a).second)
                {
                    aRevoir.push_back(ligne.a);
                }
            }
            else
            {
                verdict = "OK";
            }

            cout << "UTILISE " << ligne.a << " "
                 << ligne.b << " " << verdict << '\n';
        }
        else if (ligne.type == "TESTE")
        {
            if (couches.find(ligne.a) == couches.end())
            {
                verdict = "INCONNU";
                inconnus++;
            }
            else if (couches[ligne.a] == 1 ||
                     couches[ligne.a] == 2)
            {
                verdict = "GARDE_FOU";
                gardeFou++;

                if (dejaSignales.insert(ligne.a).second)
                {
                    aRevoir.push_back(ligne.a);
                }
            }
            else
            {
                verdict = "OK";
            }

            cout << "TESTE " << ligne.a << " "
                 << ligne.b << " " << verdict << '\n';
        }
    }

    // 3. Afficher les sept lignes finales
    cout << "COUCHE1 " << compteur[1] << '\n';
    cout << "COUCHE2 " << compteur[2] << '\n';
    cout << "COUCHE3 " << compteur[3] << '\n';

    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (aRevoir.empty())
    {
        cout << " AUCUN";
    }
    else
    {
        for (const string& nom : aRevoir)
        {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}
