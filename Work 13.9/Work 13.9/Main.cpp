#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <set>
#include <string>

using namespace std;

// Граф социальных связей
class SocialGraph {
public:
    void addConnection(const string& a, const string& b);
    vector<pair<string, string>> findPairsWithinThreeHandshakes();

private:
    unordered_map<string, vector<string>> adj;

    int bfsDistance(const string& start, const string& target);
};

void SocialGraph::addConnection(const string& a, const string& b) {
    adj[a].push_back(b);
    adj[b].push_back(a); // граф неориентированный
}

int SocialGraph::bfsDistance(const string& start, const string& target) {
    if (start == target) return 0;

    unordered_map<string, int> dist;
    queue<string> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        string current = q.front(); q.pop();
        for (const string& neighbor : adj[current]) {
            if (!dist.count(neighbor)) {
                dist[neighbor] = dist[current] + 1;
                if (neighbor == target) return dist[neighbor];
                q.push(neighbor);
            }
        }
    }

    return -1; // не достижимо
}

vector<pair<string, string>> SocialGraph::findPairsWithinThreeHandshakes() {
    vector<string> people;
    for (const auto& entry : adj) {
        people.push_back(entry.first);
    }

    set<pair<string, string>> result;

    for (size_t i = 0; i < people.size(); ++i) {
        for (size_t j = i + 1; j < people.size(); ++j) {
            int d = bfsDistance(people[i], people[j]);
            if (d != -1 && d <= 3) {
                result.insert({ people[i], people[j] });
            }
        }
    }

    return vector<pair<string, string>>(result.begin(), result.end());
}

int main() {

    setlocale(LC_ALL, "");

    SocialGraph graph;

    graph.addConnection("Олег", "Никита");
    graph.addConnection("Никита", "Настя");
    graph.addConnection("Настя", "Ваня");
    graph.addConnection("Ваня", "Женя");

    auto pairs = graph.findPairsWithinThreeHandshakes();

    for (const auto& p : pairs) {
        cout << p.first << " - " << p.second << endl;
    }

    return 0;
}
