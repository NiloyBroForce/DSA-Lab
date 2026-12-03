#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int main()
{
    string s1, s2;

    cout << "Enter first string" << endl;
    cin >> s1;

    cout << "Enter second string" << endl;
    cin >> s2;

    int n = s1.length();
    int m = s2.length();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Build DP table
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {

            if (s1[i - 1] == s2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i - 1][j],
                               dp[i][j - 1]);
            }
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }

    cout << "Length of LCS = " << dp[n][m] << endl;

    // Find the LCS
    string lcs = "";

    int i = n;
    int j = m;

    while (i > 0 && j > 0)
    {

        if (s1[i - 1] == s2[j - 1] && dp[i][j] == dp[i - 1][j - 1] + 1)
        {
            lcs += s1[i - 1];
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }

    reverse(lcs.begin(), lcs.end());

    cout << "Longest Common Subsequence = " << lcs << endl;

    return 0;
}
