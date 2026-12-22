#include <bits/stdc++.h>
using namespace std;

//! TC is O(n + m)
//! SC is O(1)

vector<int> pointCounts(int n, vector<vector<int>> &intervals)
{
    // resultant[]
    vector<int> res(n, 0);

    // 1. mark range boundaries
    for (auto it : intervals)
    {
        int l = it[0], r = it[1];
        int count = it[2];

        // signals where the addition starts
        res[l] += count;

        // signals where it stops
        if (r + 1 < n)
            res[r + 1] -= count;
    }

    // 2. build prefix sum in-place
    for (int i = 1; i < n; i++)
        res[i] += res[i - 1];

    return res;
}

int main()
{
    int n = 5;
    vector<vector<int>> intervals = {{0, 1, 9}, {1, 3, 5}, {2, 4, 7}};

    vector<int> result = pointCounts(n, intervals);

    cout << "[";
    for (int i = 0; i < n; i++)
    {
        cout << result[i];
        if (i < n - 1)
            cout << ", ";
    }
    cout << "]";

    return 0;
}