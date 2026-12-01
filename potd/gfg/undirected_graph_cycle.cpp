#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

class Solution
{
    bool cycle = false;

    void dfs(int node, int parent, vector<vector<int>> &adj, vector<bool> &vis)
    {
        // mark the curr node as visited
        vis[node] = true;

        // visit the neighbors
        for (int neighbor : adj[node])
        {
            // neighbor is already visited and neighbor != parent -> cycle present
            if (vis[neighbor] && parent != neighbor)
            {
                cycle = true;
                return;
            }

            // perform dfs on unvisited neighbors, where parent becomes the curr node
            if (!vis[neighbor])
                dfs(neighbor, node, adj, vis);
        }
    }

public:
    bool isCycle(vector<vector<int>> &adj)
    {
        int V = adj.size();

        // keep track of visited nodes
        vector<bool> vis(V, false);

        // perform dfs for every component
        for (int i = 0; i < V; i++)
        {
            // perform dfs
            if (!vis[i])
                dfs(i, -1, adj, vis);
        }

        return cycle;
    }
};

int main()
{
    vector<vector<int>> adj = {{1, 2}, {0, 2}, {0, 1, 3}, {2}};

    Solution sol;

    cout << sol.isCycle(adj);
}