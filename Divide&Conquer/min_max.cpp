#include <iostream>
#include <vector>

using namespace std;

struct Pair
{
    int minimum;
    int maximum;
};

Pair findMinMax(vector<int> &arr, int low, int high)
{
    Pair result;

    // Only one element
    if (low == high)
    {
        result.minimum = arr[low];
        result.maximum = arr[low];
        return result;
    }

    // Two elements
    if (low + 1 == high)
    {
        if (arr[low] < arr[high])
        {
            result.minimum = arr[low];
            result.maximum = arr[high];
        }
        else
        {
            result.minimum = arr[high];
            result.maximum = arr[low];
        }

        return result;
    }

    int mid = (low + high) / 2;

    Pair left = findMinMax(arr, low, mid);
    Pair right = findMinMax(arr, mid + 1, high);

    result.minimum = min(left.minimum, right.minimum);
    result.maximum = max(left.maximum, right.maximum);

    return result;
}

int main()
{
    vector<int> arr = {100, 11, 445, 1, 330, 3000};

    Pair ans = findMinMax(arr, 0, arr.size() - 1);

    cout << "Minimum = " << ans.minimum << endl;
    cout << "Maximum = " << ans.maximum << endl;

    return 0;
}
