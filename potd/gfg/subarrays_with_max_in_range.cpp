#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(1)

int solve(vector<int> &arr, int limit)
{
    int cnt = 0, res = 0;

    for (int i = 0; i < arr.size(); i++)
    {
        // valid element
        if (arr[i] <= limit)
            cnt++;

        // reset cnt
        else
            cnt = 0;

        // include the no. of subarrays
        res += cnt;
    }

    return res;
}

int countSubarrays(vector<int> &arr, int r, int l)
{
    // subarrays with elements having value <= r and
    // subarrays with elements having value <= (l - 1) ->
    // gives the total subarray with max in range
    return solve(arr, r) - solve(arr, l - 1);
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5};
    int r = 5, l = 2;

    cout << countSubarrays(arr, r, l);
}