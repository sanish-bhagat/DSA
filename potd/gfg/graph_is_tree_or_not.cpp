#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

// Perform dfs traversal on the given graph
void dfs(int node, vector<bool> &vis, vector<vector<int>> &adj)
{
    vis[node] = true;

    for (int neighbor : adj[node])
    {
        if (!vis[neighbor])
            dfs(neighbor, vis, adj);
    }
}

bool isTree(int V, vector<vector<int>> &edges)
{
    // a tree with V vertices should have exactly (V - 1) edges ->
    // if it has more, a cycle is present for sure
    if (edges.size() != V - 1)
        return false;

    // build the adjacency matrix
    vector<vector<int>> adj(V);
    for (auto e : edges)
    {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    // keep track of visited nodes
    vector<bool> vis(V, false);

    // start dfs traversal
    dfs(0, vis, adj);

    // if any vertex is not connected -> not a tree
    for (int i = 0; i < V; i++)
    {
        if (!vis[i])
            return false;
    }

    return true;
}

int main()
{
    int V = 4;
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {1, 2}, {2, 3}};

    cout << isTree(V, edges);
}