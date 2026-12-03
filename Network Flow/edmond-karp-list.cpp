#include <bits/stdc++.h>

using namespace std;

int V, E, s, t;

struct Edge
{
    int to, cap, rev;
};

vector<vector<Edge>> adj_list;

bool bfs(vector<pair<int, int>> &parent)
{

    vector<bool> visited(V, false);

    queue<int> q;
    q.push(s);
    visited[s] = true;
    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        if (node == t)
            return true; // sink reached

        for (int v = 0; v < adj_list[node].size(); v++) // index
        {
            Edge edge = adj_list[node][v];

            if (!visited[edge.to] and edge.cap > 0)
            {
                visited[edge.to] = true;
                q.push(edge.to);
                parent[edge.to] = {node, v};
            }
        }
    }
    return false;
}

int edmond_karp()
{

    int max_flow = 0;

    vector<pair<int, int>> parent(V, {-1, -1});

    while (bfs(parent))
    {
        int path_flow = INT_MAX;

        for (int v = t; v != s; v = parent[v].first)
        {
            int u = parent[v].first;
            int edgeidx = parent[v].second;

            path_flow = min(path_flow, adj_list[u][edgeidx].cap);
        }
        for (int v = t; v != s; v = parent[v].first)
        {
            int u = parent[v].first;

            int edgeidx = parent[v].second;
            int revidx = adj_list[u][edgeidx].rev;

            adj_list[u][edgeidx].cap -= path_flow;
            adj_list[v][revidx].cap += path_flow;
        }
        max_flow += path_flow;
    }
    return max_flow;
}

int main()
{
    cout << "Start\n";
    cin >> V >> E >> s >> t;

    adj_list.resize(V);

    for (int i = 0; i < E; i++)
    {
        int u, v, cost;
        cin >> u >> v >> cost;
        adj_list[u].push_back({v, cost, (int)adj_list[v].size()});
        adj_list[v].push_back({u, 0, (int)adj_list[u].size() - 1});
    }
    cout <<"Max Flow "<< edmond_karp();
    
}
/*
6 10
0 5
0 1 16
0 2 13
1 2 10
1 3 12
2 1 4
2 4 14
3 2 9
3 5 20
4 3 7
4 5 4
*/
