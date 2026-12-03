#include <iostream>
#include <vector>
using namespace std;

int n, m;
vector<vector<int>> graph;
vector<int> soln;

bool isSafe(int vertex, int color)
{
    for (int i = 1; i <= n; i++)
    {
        if (graph[vertex][i] == 1 && soln[i] == color)
            return false;
    }

    return true;
}

void mColoring(int vertex)
{
    if (vertex > n)
    {
        static int solutionNo = 1;

        cout << "Solution " << solutionNo++ << ":\n";

        for (int i = 1; i <= n; i++)
            cout << soln[i] << " ";

        cout << "\n\n";
        return;
    }

    for (int color = 1; color <= m; color++)
    {
        if (isSafe(vertex, color))
        {
            soln[vertex] = color;

            mColoring(vertex + 1);

            soln[vertex] = 0;   // Backtrack
        }
    }
}

int main()
{
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of colors: ";
    cin >> m;

    graph.resize(n + 1, vector<int>(n + 1));
    soln.resize(n + 1, 0);

    cout << "Enter adjacency matrix:\n";
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            cin >> graph[i][j];
    }

    mColoring(1);

    return 0;
}
/*
3
3
0 1 1
1 0 1
1 1 0
*/