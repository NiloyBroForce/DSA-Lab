#include <iostream>
#include <vector>

using namespace std;

int n, m;
vector<vector<int>> adj;
vector<int> match;
vector<bool> vis;

bool dfs(int u)
{
    for (int v : adj[u])
    {
        if (vis[v])
            continue;
        vis[v] = true;

        if (match[v] == -1 || dfs(match[v]))
        {
            match[v] = u;
            return true;
        }
    }
    return false;
}

void solve()
{
    cout<<"Start: ";
    cin >> n >> m;
    adj.assign(n, vector<int>());

    for (int i = 0; i < m; ++i)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    match.assign(n, -1);
    int max_matching = 0;

    for (int i = 0; i < n; ++i)
    {
        vis.assign(n, false);
        if (dfs(i))
        {
            max_matching++;
        }
    }

    cout << "Minimum Paths: " << (n - max_matching) << "\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}
/*
7 6
0 1
0 2
1 3
3 4
4 5
5 6
*/
