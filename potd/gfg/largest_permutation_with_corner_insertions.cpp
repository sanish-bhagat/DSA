#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(n)

vector<int> largestPermutation(vector<int> &arr)
{
    // using deque for both side insertions
    deque<int> dq;

    dq.push_back(arr[0]);

    for (int i = 1; i < arr.size(); i++)
    {
        // curr element is greater -> for largest permutation -> push it into the front
        if (arr[i] >= dq.front())
            dq.push_front(arr[i]);

        // push the element into the back
        else
            dq.push_back(arr[i]);
    }

    vector<int> res(dq.begin(), dq.end());

    return res;
}

int main()
{
    vector<int> arr = {3, 1, 2, 4};
    vector<int> res = largestPermutation(arr);

    for (int x : res)
        cout << x << " ";
}