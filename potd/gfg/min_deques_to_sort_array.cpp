#include <bits/stdc++.h>
using namespace std;

//! TC is O(n logn)
//! SC is O(n)

int minDeques(vector<int> &arr)
{
    int n = arr.size();

    if (n == 0)
        return 0;

    // stores {element, original idx}
    vector<pair<int, int>> idx;

    for (int i = 0; i < n; i++)
        idx.push_back({arr[i], i});

    // sort based on the increasing order of the elements
    sort(idx.begin(), idx.end());

    int cnt = 1;
    bool increasing = false;

    // traverse through the indices
    for (int i = 1; i < n; i++)
    {
        // increasing sequence
        if (idx[i].second > idx[i - 1].second)
            increasing = true;

        // else we have countered a decreasing sequence after an increasing one ->
        // increment deque count
        else if (increasing)
        {
            cnt++;
            increasing = false;
        }
    }

    return cnt;
}

int main()
{
    vector<int> arr = {3, 6, 0, 9, 5, 4};
    cout << minDeques(arr);
}