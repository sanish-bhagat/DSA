#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int solve(int u, int v, vector<int> &vis, vector<vector<int>> &adj)
{
    // dest reached
    if (u == v)
        return 1;

    // already visited -> return the computed paths
    if (vis[u] != -1)
        return vis[u];

    int paths = 0;

    // explore all the neighbors -> and count the paths
    for (int neighbor : adj[u])
        paths = (paths + solve(neighbor, v, vis, adj)) % MOD;

    return vis[u] = paths;
}

//! TC is O(V + E)
//! SC is O(V)

int countPaths(int u, int v, vector<vector<int>> &adj)
{
    int V = adj.size();

    // visited keep tracks of the no. of paths from u to v
    vector<int> vis(V, -1);

    return solve(u, v, vis, adj);
}

int main()
{
    vector<vector<int>> adj = {{1, 2, 4}, {3, 4}, {4}, {2}, {}};
    int u = 0, v = 4;

    cout << countPaths(u, v, adj);
}