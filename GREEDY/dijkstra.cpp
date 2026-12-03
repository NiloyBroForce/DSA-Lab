#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

int main() {
    int V, E;
    cin >> V >> E;

    vector<vector<pair<int, int>>> adj(V);

    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});   // remove for directed graph
    }

    int source;
    cin >> source;

    vector<int> dist(V, INF);
    vector<bool> visited(V, false);
    vector<int> parent(V, -1);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {

        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u])
            continue;



        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }

        visited[u] = true;
    }

    cout << "Shortest distances:\n";
    for (int i = 0; i < V; i++)
        cout << i << " : " << dist[i] << endl;

    cout << "\nParents:\n";
    for (int i = 0; i < V; i++)
        cout << i << " <- " << parent[i] << endl;

    return 0;
}
