#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(n)

int longestEqualK(vector<int> &arr, int k)
{
    // monotonic descreasing deque to keep track of max element in the curr window
    deque<int> dq;

    int left = 0, maxLen = 0;
    long long sum = 0;

    // sliding window technique
    for (int right = 0; right < arr.size(); right++)
    {
        // include the element in the curr window
        sum += arr[right];

        // maintain the monotonic property
        while (!dq.empty() && arr[dq.back()] <= arr[right])
            dq.pop_back();

        dq.push_back(right);

        // shrink the window if it is not valid
        while (1LL * arr[dq.front()] * (right - left + 1) - sum > k)
        {
            sum -= arr[left];

            if (dq.front() == left)
                dq.pop_front();

            left++;
        }

        // update maxLen
        maxLen = max(maxLen, right - left + 1);
    }

    return maxLen;
}

int main()
{
    vector<int> arr = {2, 4, 8, 5, 9, 6};
    int k = 6;

    cout << longestEqualK(arr, k);
}