#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main()
{
    int n, amount;
    cout << "Enter number of coin types and target amount: \n";
    cin >> n >> amount;

    vector<int> coins(n);
    cout << "Enter coin values: \n";
    for (int i = 0; i < n; i++)
    {
        cin >> coins[i];
    }

    const int INF = INT_MAX / 2;

    // 1D DP array and parent tracking array
    vector<int> dp(amount + 1, INF);
    vector<int> parent(amount + 1, -1);

    // Base cases
    dp[0] = 0;

    // Build 1D DP table
    for (int c : coins)
    {
        for (int j = c; j <= amount; j++)
        {
            if (dp[j - c] + 1 < dp[j])
            {
                dp[j] = dp[j - c] + 1;
                parent[j] = c; 
            }
        }
    }

    // Check if solution exists
    if (dp[amount] == INF)
    {
        cout << "No solution possible.\n" << endl;
        return 0;
    }

    cout << "Minimum number of coins = " << dp[amount] << endl;

    // Trace back the coins used
    vector<int> selected;
    int curr = amount;
    while (curr > 0)
    {
        int coin_used = parent[curr];
        selected.push_back(coin_used);
        curr -= coin_used;
    }

    cout << "Coins selected: ";
    for (int c : selected)
    {
        cout << c << " ";
    }
    cout << endl;

    return 0;
}
