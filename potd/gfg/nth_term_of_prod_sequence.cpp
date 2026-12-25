#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(k)

int findNthTerm(int n, vector<int> &arr)
{
    int k = arr.size();

    const int MOD = 1e9 + 7;

    // deque for sliding window
    deque<long long> dq(arr.begin(), arr.end());

    // cnt of remaining suffix prods
    int old = 0;

    long long prod;

    for (int i = k; i <= n; i++)
    {
        // rebuild suffix prods when old terms are exhausted
        if (old == 0)
        {
            for (int j = k - 2; j >= 0; j--)
                dq[j] = (dq[j] * dq[j + 1]) % MOD;

            old = k;
            prod = 1;
        }

        // calculate the next term
        long long temp = (dq.front() * prod) % MOD;

        // remove the oldest entry
        dq.pop_front();
        old--;

        // insert the newly generated term
        dq.push_back(temp);

        // update the running prod
        prod = (prod * temp) % MOD;
    }

    return dq.back();
}

int main()
{
    int n = 5;
    vector<int> arr = {1, 2, 3};
    cout << findNthTerm(n, arr);
    return 0;
}