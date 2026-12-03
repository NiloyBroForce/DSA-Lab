#include <bits/stdc++.h>

using namespace std;

int V, s, t;

vector<vector<int>> matrix;

bool bfs(vector<int> &parent)
{

    vector<bool> visited(V, false);

    queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        if (u == t)
            return true; // sink reached

        for (int v = 0; v < V; v++) // index
        {
            if (!visited[v] and matrix[u][v] > 0)
            {
                visited[v] = true;
                q.push(v);
                parent[v] = u;
            }
        }
    }
    return false;
}

int edmond_karp()
{

    int max_flow = 0;

    vector<int> parent(V, -1);

    while (bfs(parent))
    {
        int path_flow = INT_MAX;

        for (int v = t; v != s; v = parent[v])
        {
            int u = parent[v];
            path_flow = min(path_flow, matrix[u][v]);
        }
        for (int v = t; v != s; v = parent[v])
        {
            int u = parent[v];

            matrix[u][v] -= path_flow;
            matrix[v][u] += path_flow;
        }
        max_flow += path_flow;
    }
    return max_flow;
}

int main()
{
    cout << "Start\n";
    cin >> V >> s >> t;

    matrix.resize(V, vector<int>(V, 0));

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)

        {
            cin >> matrix[i][j];
        }
    }
    cout <<"Max Flow "<< edmond_karp();
}

/*
            6 0 5
            0 16 13 0  0 0
            0 0  10 12 0 0
            0 4   0 0 14 0
            0 0   9 0  0 20
            0 0   0 7  0 4
            0 0   0 0  0 0
*/
