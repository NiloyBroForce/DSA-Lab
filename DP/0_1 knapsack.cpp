#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, W;
    cout << "Enter number of objects and knapsack capacity: " << endl;
    cin >> n >> W;

    vector<int> weight(n+1), profit(n+1);

    for (int i = 1; i <= n; i++) {
        cout << "Enter weight and profit of object " << i << ": " << endl;
        cin >> weight[i] >> profit[i];
    }

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Build DP table
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (weight[i] <= w) {
                dp[i][w] = max(dp[i - 1][w],
                               profit[i] + dp[i - 1][w - weight[i]]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

     for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= W; j++) {
          cout<<dp[i][j]<<" ";
        }
        cout<<endl;
     }

    cout << "Maximum Profit = " << dp[n][W] << endl;

    // Find selected items
    vector<int> selected;
    int w = W;

    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(i);
            w -= weight[i];
        }
    }

    reverse(selected.begin(), selected.end());

    cout << "Selected items:\n";
    cout << "Object\tWeight\tProfit\n";
    for (int item : selected)
        cout << item << "\t" << weight[item] << "\t" << profit[item] << endl;

    return 0;
}
