#include <iostream>
#include <vector>
using namespace std;

int n, target;
vector<int> w;         // 1-indexed
vector<int> soln;     

void sumOfSubsets(int i, int currentSum, int remainingSum)
{
    if (currentSum == target)
    {
        cout << "{ ";
        for (int j = 1; j <= n; j++)
        {
            if (soln[j])
                cout << w[j] << " ";
        }
        cout << "}" << endl;
        return;
    }

    if (i > n)
        return;

    if (currentSum > target)
        return;

    // Bounding condition
    if (currentSum + remainingSum < target)
        return;

    // Include current element
    soln[i] = 1;
    sumOfSubsets(i + 1,
                 currentSum + w[i],
                 remainingSum - w[i]);

    // Exclude current element
    soln[i] = 0;
    sumOfSubsets(i + 1,
                 currentSum,
                 remainingSum - w[i]);
}

int main()
{
    cout<<"Enter no. of items stored in the array"<<endl;
    cin >> n;

    w.resize(n + 1);
    soln.resize(n + 1, 0);

    int remainingSum = 0;

    for (int i = 1; i <= n; i++)
    {
        cout<<"Enter "<<(i)<<" th item, stored in the array"<<endl;
        cin >> w[i];
        remainingSum += w[i];
    }

    cout<<"Enter Target Sum"<<endl;
    cin >> target;

    cout << "Possible subsets:\n";
    sumOfSubsets(1, 0, remainingSum);

    return 0;
}
