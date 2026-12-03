#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// 1 = First Element
// 2 = Middle Element
// 3 = Random Element

int partition(vector<int> &arr, int low, int high, int pivotChoice)
{
    // Choose Pivot
    if (pivotChoice == 2)
    {
        int mid = (low + high) / 2;
        swap(arr[low], arr[mid]);
    }
    else if (pivotChoice == 3)
    {
        int randomIndex = low + rand() % (high - low + 1);
        swap(arr[low], arr[randomIndex]);
    }

    // Hoare Partition
    int pivot = arr[low];

    int i = low + 1;
    int j = high;

    while (true)
    {
        while (i <= high && arr[i] <= pivot)
            i++;

        while (arr[j] > pivot)
            j--;

        if (i < j)
            swap(arr[i], arr[j]);
        else
            break;
    }

    swap(arr[low], arr[j]);

    return j;
}

void quickSort(vector<int> &arr, int low, int high,int pivotChoice)
{
    if (low < high)
    {
        int pivotIndex = partition(arr, low, high, pivotChoice);

        quickSort(arr, low, pivotIndex - 1,pivotChoice);
        quickSort(arr, pivotIndex + 1, high,pivotChoice);
    }
}

int main()
{
    srand(time(0));
    int pivotChoice;
    vector<int> arr = {50, 70, 60, 90, 40, 80, 10, 20, 30};

    cout << "Choose Pivot Method:\n";
    cout << "1. First Element\n";
    cout << "2. Middle Element\n";
    cout << "3. Random Element\n";
    cout << "Enter Choice: ";
    cin >> pivotChoice;

    quickSort(arr, 0, arr.size() - 1,pivotChoice);

    cout << "\nSorted Array:\n";

    for (int x : arr)
        cout << x << " ";

    return 0;
}
