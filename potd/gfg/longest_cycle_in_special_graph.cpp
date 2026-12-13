#include <bits/stdc++.h>
using namespace std;

//! TC is O(V)
//! SC is O(V)

int dfs(int node, vector<bool> &vis, vector<int> &dist, vector<vector<int>> &adj)
{
    // mark the node as visited
    vis[node] = true;
    int temp = -1;

    // explore the neighbors
    for (int neighbor : adj[node])
    {
        if (!vis[neighbor])
        {
            dist[neighbor] = dist[node] + 1;
            temp = max(temp, dfs(neighbor, vis, dist, adj));
        }

        // already in the curr dfs path -> cycle present
        else if (dist[neighbor] != -1)
            temp = max(temp, dist[node] - dist[neighbor] + 1);
    }

    // backtrack
    dist[node] = -1;

    return temp;
}

int longestCycle(vector<vector<int>> &adj)
{
    int V = adj.size();

    // keep track of visited nodes and
    // max depth of each node in curr dfs path
    vector<bool> vis(V, false);
    vector<int> dist(V, -1);

    int ans = -1;

    for (int i = 0; i < V; i++)
    {
        if (!vis[i])
        {
            dist[i] = 0;
            ans = max(ans, dfs(i, vis, dist, adj));
        }
    }

    return ans;
}

int main()
{
    vector<vector<int>> adj = {{5}, {0}, {4}, {1}, {6}, {6}, {3}};

    int result = longestCycle(adj);
    cout << result << endl;
    return 0;
}