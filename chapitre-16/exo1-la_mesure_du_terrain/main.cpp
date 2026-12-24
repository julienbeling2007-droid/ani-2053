
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct File
{
    string name;
    string location;
    long long lines;
};

int main()
{
    int n;
    cin >> n;

    vector<File> files;
    unordered_map<string, int> index;
    
    vector<long long> indegree;

    // 1. Lecture des fichiers
    for (int i = 0; i < n; i++)
    {
        File file;

        cin >> file.name >> file.location >> file.lines;

        files.push_back(file);
        index[file.name] = i;
        indegree.push_back(0);
    }

    // 2. Lecture des inclusions
    vector<vector<int>> graph(n);

    int m;
    cin >> m;

    for (int i = 0; i < m; i++)
    {
        string a, b;
        cin >> a >> b;

        int u = index[a];
        int v = index[b];

        graph[u].push_back(v);
        indegree[v]++;
    }

    // 3. Calcul des lignes par lieu
    vector<string> locationOrder;
    unordered_map<string, long long> locationLines;

    long long total = 0;

    for (const File& file : files)
    {
        if (locationLines.find(file.location) == locationLines.end())
        {
            locationOrder.push_back(file.location);
            locationLines[file.location] = 0;
        }

        locationLines[file.location] += file.lines;
        total += file.lines;
    }

    // 4. Identification des points d'entrée
    vector<int> entries;

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            entries.push_back(i);
        }
    }

    // 5. Calcul de SEUL et AVEC
    long long entrees = 0;
    long long bestAvec = -1;

    int bestEntry = -1;

    for (int entry : entries)
    {
        long long avec = 0;

        vector<bool> visited(n, false);
        vector<int> stack;

        stack.push_back(entry);

        while (!stack.empty())
        {
            int current = stack.back();
            stack.pop_back();

            if (visited[current])
                continue;

            visited[current] = true;

            avec += files[current].lines;

            for (int next : graph[current])
            {
                if (!visited[next])
                {
                    stack.push_back(next);
                }
            }
        }

        // Affichage du point d'entrée
        cout << files[entry].name
             << " SEUL " << files[entry].lines
             << " AVEC " << avec << '\n';

        entrees += files[entry].lines;

        // Recherche du meilleur point d'entrée
        // Le signe > conserve le premier en cas d'égalité.
        if (avec > bestAvec)
        {
            bestAvec = avec;
            bestEntry = entry;
        }
    }

    // 6. Affichage des lieux
    for (const string& location : locationOrder)
    {
        cout << "LIEU " << location
             << " " << locationLines[location] << '\n';
    }

    // 7. Statistiques finales
    long long cachees = total - entrees;

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entrees << '\n';
    cout << "CACHEES " << cachees << '\n';

    if (bestEntry == -1)
    {
        cout << "COMMENCER_PAR AUCUN\n";
    }
    else
    {
        cout << "COMMENCER_PAR "
             << files[bestEntry].name << '\n';
    }

    long long part = 0;

    if (bestEntry != -1 && total > 0)
    {
        part = static_cast<long long>(
            (static_cast<__int128>(100) * bestAvec) / total
        );
    }

    cout << "PART " << part << '\n';

    return 0;
}
