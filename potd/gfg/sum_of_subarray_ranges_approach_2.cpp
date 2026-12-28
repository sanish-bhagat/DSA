#include <bits/stdc++.h>
using namespace std;

//! TC is O(n)
//! SC is O(n)

int subMax(vector<int> &arr)
{
    int n = arr.size();

    // stores the index of greater element
    vector<int> nge(n), pge(n);

    // monotonic decreasing stack
    stack<int> st;

    // traverse from left to right for previous greater element
    for (int i = 0; i < n; i++)
    {
        // maintain the monotonic property
        while (!st.empty() && arr[st.top()] < arr[i])
            st.pop();

        pge[i] = st.empty() ? -1 : st.top();

        st.push(i);
    }

    while (!st.empty())
        st.pop();

        // traverse from right to left
    for (int i = n - 1; i >= 0; i--)
    {
        // maintain monotonic property
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();

        nge[i] = st.empty() ? n : st.top();

        st.push(i);
    }

    // calculate the total sum, by including the every element for their contribution
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        int left = i - pge[i];
        int right = nge[i] - i;

        sum += (arr[i] * left * right);
    }

    return sum;
}

int subMin(vector<int> &arr)
{
    int n = arr.size();

    vector<int> nse(n), pse(n);

    // monotonic increasing stack
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        // maintain monotonic property
        while (!st.empty() && arr[st.top()] > arr[i])
            st.pop();

        pse[i] = st.empty() ? -1 : st.top();

        st.push(i);
    }

    while (!st.empty())
        st.pop();

    for (int i = n - 1; i >= 0; i--)
    {
        // maintain monotonic property
        while (!st.empty() && arr[st.top()] >= arr[i])
            st.pop();

        nse[i] = st.empty() ? n : st.top();

        st.push(i);
    }

    // calculate total sum
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        int left = i - pse[i];
        int right = nse[i] - i;

        sum += (arr[i] * left * right);
    }

    return sum;
}

int subarrayRanges(vector<int> &arr)
{
    return (subMax(arr) - subMin(arr));
}

int main()
{
    vector<int> arr = {-32, 0, -2, 72};
    cout << subarrayRanges(arr);
}