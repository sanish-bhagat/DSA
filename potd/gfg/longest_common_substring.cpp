#include <bits/stdc++.h>
using namespace std;

//! TC is O(n * m)
//! SC is O(n)

int longCommSubstr(string &s1, string &s2)
{
    int n = s1.size(), m = s2.size();

    // s2 is longer than s1
    if (n > m)
        return longCommSubstr(s2, s1);

    // keep track of previous row values
    vector<int> prev(m + 1, 0);

    int res = 0;

    // itertate through every index
    for (int i = 1; i <= n; i++)
    {
        // keep track of curr row values
        vector<int> curr(m + 1, 0);

        for (int j = 1; j <= m; j++)
        {
            // character matches -> extend the substring
            if (s1[i - 1] == s2[j - 1])
            {
                curr[j] = prev[j - 1] + 1;
                res = max(res, curr[j]);
            }

            // else, start a new substring from the curr character
            else
                curr[j] = 0;
        }

        // update the state
        prev = curr;
    }

    return res;
}

int main()
{
    string s1 = "acbc", s2 = "abc";
    cout << longCommSubstr(s1, s2);
}