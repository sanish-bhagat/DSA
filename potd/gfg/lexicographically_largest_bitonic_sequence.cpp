#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(1)

vector<int> bitonicArray(int n, int l, int r)
{
    // base case -> not possible to generate the sequence
    if (n > (r - l) * 2 + 1)
        return {-1};

    // count of decreasing values starting from r
    int decreasingCnt = min(n - 1, r - l + 1);
    int increasingCnt = n - 1 - decreasingCnt;

    vector<int> res;

    // insert increasing values
    while (increasingCnt > 0)
    {
        res.push_back(r - 1 - increasingCnt);
        increasingCnt--;
    }

    // insert the max value before peak element
    res.push_back(r - 1);

    // insert decreasing elements starting from r
    for (int i = r; i >= l && decreasingCnt > 0; i--)
    {
        res.push_back(i);
        decreasingCnt--;
    }

    return res;
}

int main()
{
    int n = 5, l = 3, r = 10;
    vector<int> res = bitonicArray(n, l, r);
    for (auto val : res)
        cout << val << " ";
    cout << endl;

    return 0;
}