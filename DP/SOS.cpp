#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {

    int n, target;

    cout << "Enter number of elements and target sum" << endl;
    cin >> n >> target;

    vector<int> arr(n + 1);

    for (int i = 1; i <= n; i++) {
        cout << "Enter value of element " << i << endl;
        cin >> arr[i];
    }

    vector<vector<bool>> dp(n + 1, vector<bool>(target + 1, false));

    // Base cases
    for (int i = 0; i <= n; i++)
        dp[i][0] = true;

    // Build DP table
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= target; j++) {

            if (arr[i] <= j) {
                dp[i][j] = dp[i - 1][j] || dp[i - 1][j - arr[i]];
            } else {
                dp[i][j] = dp[i - 1][j];
            }

        }
    }

     for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= target; j++) {
          cout<<dp[i][j]<<" ";
        }
        cout<<endl;
     }

    if (!dp[n][target]) {
        cout << "No subset exists." << endl;
        return 0;
    }

    cout << "Subset exists." << endl;

    // Find selected elements
    vector<int> selected;
    int j = target;

    for (int i = n; i > 0 && j > 0; i--) {

        if (dp[i][j] != dp[i - 1][j]) {
            selected.push_back(arr[i]);
            j -= arr[i];
        }

    }

    reverse(selected.begin(), selected.end());

    cout << "Selected elements: ";
    for (int x : selected)
        cout << x << " ";

    cout << endl;

    return 0;
}
/*
4 9
2 3 4 5

*/