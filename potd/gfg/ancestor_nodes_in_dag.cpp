#include <bits/stdc++.h>
using namespace std;

//! TC is O(V * (E + V log V))
//! SC is O(V * V)

vector<vector<int>> findAncestors(vector<vector<int>> &adj)
{
    int n = adj.size();

    vector<unordered_set<int>> ancestors(n);
    vector<int> inDeg(n, 0);
    queue<int> q;

    // Compute in-degree from adjacency list
    for (int u = 0; u < n; u++)
    {
        for (int v : adj[u])
        {
            inDeg[v]++;
        }
    }

    // Enqueue nodes with zero in-degree
    for (int i = 0; i < n; i++)
    {
        if (inDeg[i] == 0)
            q.push(i);
    }

    // Process nodes in topological order
    int count = 0;

    while (!q.empty())
    {
        int cur = q.front();
        q.pop();
        count++;

        for (int desc : adj[cur])
        {
            // Add all ancestors of current to descendant
            for (int anc : ancestors[cur])
            {
                ancestors[desc].insert(anc);
            }

            // Add current as ancestor
            ancestors[desc].insert(cur);

            if (--inDeg[desc] == 0)
                q.push(desc);
        }
    }

    // Check whether the graph contains a cycle
    if (count != n)
        return {};

    vector<vector<int>> result(n);

    for (int i = 0; i < n; i++)
    {
        result[i].assign(ancestors[i].begin(), ancestors[i].end());
        sort(result[i].begin(), result[i].end());
    }

    return result;
}

int main()
{
    vector<vector<int>> adj = {{4}, {2}, {}, {}, {1, 3}};
    vector<vector<int>> ancestors = findAncestors(adj);

    cout << "[";
    for (int i = 0; i < ancestors.size(); i++)
    {
        cout << "[";

        for (int j = 0; j < ancestors[i].size(); j++)
        {
            cout << ancestors[i][j];

            if (j + 1 < ancestors[i].size())
                cout << ", ";
        }

        cout << "]";

        if (i + 1 < ancestors.size())
            cout << ", ";
    }
    cout << "]\n";

    return 0;
}