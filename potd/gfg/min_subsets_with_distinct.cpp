#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(n)

int minSubsets(vector<int> &arr)
{
    // freq hashmap
    unordered_map<int, int> mp;

    // there is always one subset
    int cnt = 1;

    for (int x : arr)
    {
        // duplicate element ->
        // min no. of subsets = max freq of an element encountered
        if (mp.count(x))
            cnt = max(cnt, mp[x] + 1);

        mp[x]++;
    }

    return cnt;
}

int main()
{
    vector<int> arr = {1, 2, 3, 3, 4};
    cout << minSubsets(arr);
}