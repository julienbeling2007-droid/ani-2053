#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <set>
#include <utility>
using namespace std;

struct Node {
    unordered_map<string, string> inputs;
    unordered_map<string, string> outputs;
};

struct Link {
    int from;
    int to;
    string outPort;
    string inPort;
    bool faulty;
    bool active;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string policy;
    if (!(cin >> policy)) return 0;

    unordered_map<string, int> nodeIndex;
    vector<string> nodeNames;
    vector<Node> nodes;
    vector<unordered_map<int, int>> adj;
    vector<Link> links;
    unordered_map<string, int> inputLink;
    set<pair<string, string>> conversions;

    auto makeInputKey = [](int node, const string& port) {
        string k = to_string(node);
        k.push_back('\0');
        k += port;
        return k;
    };

    auto existsPath = [&](int start, int target) -> bool {
        vector<char> visited(nodes.size(), false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const auto& entry : adj[u]) {
                int v = entry.first;
                int count = entry.second;
                if (count <= 0) continue;
                if (v == target) return true;
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return false;
    };

    auto removeLink = [&](int id) {
        Link& L = links[id];
        if (!L.active) return;
        L.active = false;

        auto& m = adj[L.from];
        auto it = m.find(L.to);
        if (it != m.end()) {
            --it->second;
            if (it->second == 0) m.erase(it);
        }
    };

    auto addLink = [&](int from, int to, const string& outPort,
                       const string& inPort, bool faulty) -> int {
        int id = static_cast<int>(links.size());
        links.push_back({from, to, outPort, inPort, faulty, true});
        adj[from][to]++;
        inputLink[makeInputKey(to, inPort)] = id;
        return id;
    };

    string cmd;
    while (cin >> cmd) {
        if (cmd == "NOEUD") {
            string nom;
            cin >> nom;
            if (!nodeIndex.count(nom)) {
                int id = static_cast<int>(nodes.size());
                nodeIndex[nom] = id;
                nodeNames.push_back(nom);
                nodes.push_back(Node{});
                adj.emplace_back();
            }
        } else if (cmd == "ENTREE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;
            auto it = nodeIndex.find(nom);
            if (it != nodeIndex.end()) {
                nodes[it->second].inputs[prise] = type;
            }
        } else if (cmd == "SORTIE") {
            string nom, prise, type;
            cin >> nom >> prise >> type;
            auto it = nodeIndex.find(nom);
            if (it != nodeIndex.end()) {
                nodes[it->second].outputs[prise] = type;
            }
        } else if (cmd == "CONVERSION") {
            string de, vers;
            cin >> de >> vers;
            conversions.insert({de, vers});
        } else if (cmd == "LIER") {
            string a, sortie, b, entree;
            cin >> a >> sortie >> b >> entree;

            string result;

            auto ita = nodeIndex.find(a);
            auto itb = nodeIndex.find(b);

            if (ita == nodeIndex.end() || itb == nodeIndex.end()) {
                result = "REFUSE NOEUD_INCONNU";
            } else {
                int ia = ita->second;
                int ib = itb->second;

                if (ia == ib) {
                    result = "REFUSE MEME_NOEUD";
                } else {
                    Node& na = nodes[ia];
                    Node& nb = nodes[ib];

                    auto outIt = na.outputs.find(sortie);
                    auto inIt = nb.inputs.find(entree);

                    if (outIt == na.outputs.end() || inIt == nb.inputs.end()) {
                        if (na.inputs.count(sortie) || nb.outputs.count(entree)) {
                            result = "REFUSE SENS";
                        } else {
                            result = "REFUSE PRISE_INCONNUE";
                        }
                    } else {
                        const string& typeSortie = outIt->second;
                        const string& typeEntree = inIt->second;

                        bool compatible =
                            (typeSortie == typeEntree) ||
                            (conversions.count({typeSortie, typeEntree}) > 0);

                        bool faulty = false;

                        if (!compatible) {
                            if (policy == "EMPECHER") {
                                result = "REFUSE TYPE";
                            } else {
                                faulty = true;
                            }
                        }

                        if (result.empty()) {
                            if (existsPath(ib, ia)) {
                                result = "REFUSE BOUCLE";
                            } else {
                                string key = makeInputKey(ib, entree);
                                bool replaced = false;

                                auto oldIt = inputLink.find(key);
                                if (oldIt != inputLink.end()) {
                                    int oldId = oldIt->second;
                                    if (oldId >= 0 &&
                                        oldId < static_cast<int>(links.size()) &&
                                        links[oldId].active) {
                                        removeLink(oldId);
                                        replaced = true;
                                    }
                                }

                                addLink(ia, ib, sortie, entree, faulty);

                                if (faulty && policy == "SIGNALER") {
                                    result = "ROUGE";
                                } else {
                                    result = "ACCEPTE";
                                }

                                if (replaced) {
                                    result += " REMPLACE";
                                }
                            }
                        }
                    }
                }
            }

            cout << "LIER " << a << ' ' << sortie << ' '
                 << b << ' ' << entree << ' ' << result << '\n';
        }
    }

    int liens = 0;
    int fautifs = 0;

    for (const Link& L : links) {
        if (L.active) {
            ++liens;
            if (L.faulty) ++fautifs;
        }
    }

    int signales = (policy == "SIGNALER") ? fautifs : 0;

    cout << "LIENS " << liens << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    vector<vector<int>> incoming(nodes.size());
    for (const Link& L : links) {
        if (L.active) {
            incoming[L.to].push_back(L.from);
        }
    }

    vector<char> written(nodes.size(), false);
    vector<int> order;

    while (true) {
        bool progress = false;

        for (int i = 0; i < static_cast<int>(nodes.size()); ++i) {
            if (written[i]) continue;

            bool ok = true;
            for (size_t j = 0; j < incoming[i].size(); ++j) {
                int src = incoming[i][j];
                if (!written[src]) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                written[i] = true;
                order.push_back(i);
                progress = true;
            }
        }

        if (!progress) break;
        if (order.size() == nodes.size()) break;
    }

    if (nodes.empty()) {
        cout << "ORDRE AUCUN\n";
    } else {
        cout << "ORDRE";
        for (size_t i = 0; i < order.size(); ++i) {
            cout << ' ' << nodeNames[order[i]];
        }
        cout << '\n';
    }

    cout << "EXECUTION " << (fautifs > 0 ? "ECHEC" : "OK") << '\n';

    return 0;
}