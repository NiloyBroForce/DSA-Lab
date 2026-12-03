#include <bits/stdc++.h>

using namespace std;

int V, E, s, t;

struct Edge
{
    int to, cap, rev;
};

vector<vector<Edge>> adj_list;

bool dfs(int node, vector<bool> &visited, vector<pair<int, int>> &parent)
{
    if(node==s){
        fill(visited.begin(),visited.end(),false);
    }

    visited[node] = true;

    if (node == t)
        return true;

    for (int v = 0; v < adj_list[node].size(); v++) // index
    {
        Edge edge = adj_list[node][v];

        if (!visited[edge.to] and edge.cap > 0)
        {
            parent[edge.to] = {node, v};
            if(dfs(edge.to, visited, parent))return true;
        }
    }
    return false;
}

int ford_fulkerson()
{
    int max_flow = 0;

    int u, v, edgeidx, revidx;

    vector<pair<int, int>> parent(V, {-1, -1});
    vector<bool> visited(V, false);
    
    while (dfs(s, visited, parent))
    {

        int path_flow = INT_MAX;

        for (v = t; v != s; v = parent[v].first)
        {
            u = parent[v].first;
            edgeidx = parent[v].second;
            path_flow = min(path_flow, adj_list[u][edgeidx].cap);
        }
        for (v = t; v != s; v = parent[v].first)
        {
            u = parent[v].first;
            edgeidx = parent[v].second;
            revidx=adj_list[u][edgeidx].rev;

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
    cout << ford_fulkerson();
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