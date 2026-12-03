#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, amount;

    cout << "Enter number of coin types and target amount" << endl;
    cin >> n >> amount;

    vector<int> coin(n + 1);

    for (int i = 1; i <= n; i++) {
        cout << "Enter value of coin " << i << endl;
        cin >> coin[i];
    }

    const int INF = INT_MAX / 2;

    vector<vector<int>> dp(n + 1, vector<int>(amount + 1, INF));

    // Base cases
    for (int i = 0; i <= n; i++)
        dp[i][0] = 0;

    // Build DP table
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= amount; j++) {

            if (coin[i] <= j) {
                dp[i][j] = min(dp[i - 1][j],
                               dp[i][j - coin[i]] + 1);
            } else {
                dp[i][j] = dp[i - 1][j];
            }

        }
    }

     for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= amount; j++) {
          cout<<dp[i][j]<<" ";
        }
        cout<<endl;
     }

    if (dp[n][amount] == INF) {
        cout << "No solution possible." << endl;
        return 0;
    }

    cout << "Minimum number of coins = " << dp[n][amount] << endl;

    // Find selected coins
    vector<int> selected;
    int j = amount;

    for (int i = n; i > 0 && j > 0;) {

        if (dp[i][j] == dp[i - 1][j]) {
            i--;
        } else {
            selected.push_back(coin[i]);
            j -= coin[i];
        }

    }

    reverse(selected.begin(), selected.end());

    cout << "Coins selected: ";
    for (int c : selected)
        cout << c << " ";
    cout << endl;

    return 0;
}


