#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(n)

int minTime(vector<int> &times)
{
    // sort in increasing order of times
    sort(times.begin(), times.end());

    int n = times.size();

    // base cases
    if (n == 1)
        return times[0];

    if (n == 2)
        return times[1];

    if (n == 3)
        return times[0] + times[1] + times[2];

    // base cases
    int prev2 = times[1];
    int prev1 = times[0] + times[1] + times[2];
    int curr = -1;

    // calculate min crossing time iteratively
    for (int i = 4; i <= n; i++)
    {
        // case1: send two fastest people first and then the fastest one returns
        int option1 = times[1] + times[0] + times[i - 1] + times[1];

        // case2: send two slowest people first and the second fastest returns
        int option2 = times[i - 1] + times[0] + times[i - 2] + times[0];

        // calculate the min crossing time for ith people
        curr = min(prev2 + option1, prev2 + option2);

        // update the states
        prev2 = prev1;
        prev1 = curr;
    }

    return curr;
}

int main()
{
    vector<int> times = {1, 2, 5, 8};
    cout << minTime(times);
    return 0;
}