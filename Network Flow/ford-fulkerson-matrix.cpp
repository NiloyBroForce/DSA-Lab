#include <bits/stdc++.h>

using namespace std;

int V, s, t;

vector<vector<int>> matrix;

    bool dfs(int node, vector<bool> &visited, vector<int> &parent){

        if (node == s)
    {
        fill(visited.begin(), visited.end(), false);
    }

    visited[node] = true;

    if (node == t)
        return true;

    for (int v = 0; v < V; v++)
    {

        if (!visited[v] and matrix[node][v] > 0)
        {
            parent[v] = node;
            if (dfs(v, visited, parent))
                return true;
        }
}
return false;
}

int ford_fulkerson(){
int max_flow=0;

int u,v;
vector<int>parent(V,-1);
vector<bool>visited(V,false);

while(dfs(s,visited,parent)){

    int path_flow=INT_MAX;

    for(v=t;v!=s;v=parent[v]){
        u=parent[v];
        path_flow=min(path_flow,matrix[u][v]);
    }
    for (v = t; v != s; v = parent[v])
    {
        u = parent[v];
        matrix[u][v]-=path_flow;
        matrix[v][u] += path_flow;
    }
    max_flow+=path_flow;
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
    cout <<"Max Flow "<< ford_fulkerson();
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
