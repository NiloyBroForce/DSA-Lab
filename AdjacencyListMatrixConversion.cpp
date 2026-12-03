#include <iostream>
#include <vector>

using namespace std;

// Convert Adjacency Matrix -> Adjacency List
vector<vector<int>> matrixToList(const vector<vector<int>> &matrix)
{
    int n = matrix.size();
    vector<vector<int>> adjList(n);

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (matrix[i][j] != 0)
            { // Edge exists
                adjList[i].push_back(j);
            }
        }
    }
    return adjList;
}

// Convert Adjacency List -> Adjacency Matrix
vector<vector<int>> listToMatrix(const vector<vector<int>> &adjList)
{
    int n = adjList.size();
    vector<vector<int>> matrix(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i)
    {
        for (int neighbor : adjList[i])
        {
            matrix[i][neighbor] = 1;
        }
    }
    return matrix;
}

void printMatrix(const vector<vector<int>> &matrix)
{
    for (const auto &row : matrix)
    {
        for (int val : row)
        {
            cout << val << " ";
        }
        cout << "\n";
    }
}

// Helper function to print an Adjacency List
void printList(const vector<vector<int>> &adjList)
{
    for (int i = 0; i < adjList.size(); ++i)
    {
        cout << i << ": ";
        for (int neighbor : adjList[i])
        {
            cout << neighbor << " ";
        }
        cout << "\n";
    }
}

int main()
{
    vector<vector<int>> originalMatrix = {
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {1, 0, 0, 1},
        {0, 0, 0, 0}};

    cout << "\n Original Matrix \n";
    printMatrix(originalMatrix);

    // 1. Convert Matrix to List
    vector<vector<int>> adjList = matrixToList(originalMatrix);
    cout << "\n Converted to Adjacency List \n";
    printList(adjList);

    // 2. Convert List back to Matrix
    vector<vector<int>> reconstructedMatrix = listToMatrix(adjList);
    cout << "\n Converted Back to Adjacency Matrix \n";
    printMatrix(reconstructedMatrix);

    return 0;
}
