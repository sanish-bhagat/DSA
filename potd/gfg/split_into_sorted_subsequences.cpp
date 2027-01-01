#include <bits/stdc++.h>
using namespace std;

//! TC is O(n logn)
//! SC is O(n)

int minDecreasingSub(vector<int> &arr)
{
    vector<int> res;

    for (int x : arr)
    {
        // finds the 1st element strictly greater than x
        auto it = upper_bound(res.begin(), res.end(), x);

        // a new subsequence is required
        if (it == res.end())
            res.push_back(x);

        // replace it with x to extend the subsequence
        else
            *it = x;
    }

    // res[] size indicates the no. of min subsequences needed
    return res.size();
}

int main()
{
    vector<int> arr = {3, 5, 1, 2};

    cout << minDecreasingSub(arr);
    return 0;
}