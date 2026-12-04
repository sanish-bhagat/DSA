#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

class Solution
{
    bool cycle = false;

    void dfs(int node, vector<vector<int>> &adj, vector<bool> &vis, vector<bool> &path)
    {
        // mark the curr node as visited
        vis[node] = true;
        path[node] = true;

        // visit the neighbors
        for (int neighbor : adj[node])
        {
            // curr node is already visited and already in curr path
            if (vis[neighbor] && path[neighbor])
            {
                cycle = true;
                return;
            }

            // visit the neighbor
            if (!vis[neighbor])
                dfs(neighbor, adj, vis, path);
        }

        // remove the curr node from the curr path
        path[node] = false;
        return;
    }

public:
    bool isCyclic(vector<vector<int>> &adj)
    {
        int V = adj.size();

        // keep track of vis nodes and curr path nodes
        vector<bool> vis(V, false);
        vector<bool> path(V, false);

        // perform dfs
        for (int i = 0; i < V; i++)
        {
            if (!vis[i])
                dfs(i, adj, vis, path);
        }

        return cycle;
    }
};

int main()
{
    vector<vector<int>> adj = {{1}, {2}, {0, 3}, {}};

    Solution sol;
    cout << sol.isCyclic(adj);
}