#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(1)

int getMinDiff(vector<int> &arr, int k)
{
    // sort the arr[] in iincreasing order
    sort(arr.begin(), arr.end());

    int n = arr.size();

    int res = arr[n - 1] - arr[0];

    for (int i = 1; i < n; i++)
    {
        // element becomes negative after performing the operation -> skip it
        if (arr[i] - k < 0)
            continue;

        // take the min and max by performing the operations
        int mini = min(arr[0] + k, arr[i] - k);
        int maxi = max(arr[i - 1] + k, arr[n - 1] - k);

        // update the min res
        res = min(res, maxi - mini);
    }

    return res;
}

int main()
{
    int k = 3;
    vector<int> arr = {3, 9, 12, 16, 20};

    cout << getMinDiff(arr, k);
}