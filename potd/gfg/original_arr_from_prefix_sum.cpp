#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(1)

vector<int> decodeArray(vector<int> &presum)
{
    // keep track of previous index value
    int prev = presum[0];

    for (int i = 1; i < presum.size(); i++)
    {
        int temp = presum[i];

        // reconstruct the curr element using the prefix sum[]
        presum[i] = (temp - prev);

        // update prev state
        prev = temp;
    }

    // return the reconstructed original arr[]
    return presum;
}

int main()
{
    vector<int> presum = {45, 57, 63, 78, 89, 97};

    vector<int> res = decodeArray(presum);

    for (int x : res)
        cout << x << " ";
}