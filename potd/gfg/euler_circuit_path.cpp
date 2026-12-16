#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

void dfs(int node, vector<bool> &vis, vector<vector<int>> &adj)
{
    vis[node] = true;

    for (int neighbor : adj[node])
    {
        if (!vis[neighbor])
            dfs(neighbor, vis, adj);
    }
}

int isEulerCircuit(vector<vector<int>> &adj)
{
    int V = adj.size();

    // keep track of visited nodes
    vector<bool> vis(V, false);

    int start = -1;

    // find the start node for dfs traversal
    for (int i = 0; i < V; i++)
    {
        if (adj[i].size() > 0)
        {
            start = i;
            break;
        }
    }

    // no edges present -> graph is trivvially eulerian
    if (start == -1)
        return 2;

    // peform dfs
    dfs(start, vis, adj);

    // if any vertex belongs to another component and has not been visited -> not a eulerian path
    for (int i = 0; i < V; i++)
    {
        if (adj[i].size() > 0 && !vis[i])
            return 0;
    }

    // find the no. of vertices with odd degrees
    int odd = 0;
    for (int i = 0; i < V; i++)
    {
        if (adj[i].size() % 2 != 0)
            odd++;
    }

    // zero vertices have odd degree -> eulerian cycle exists
    if (odd == 0)
        return 2;

    // two vertices have odd degree -> eulerian path exists
    else if (odd == 2)
        return 1;

    return 0;
}

int main()
{
    vector<vector<int>> adj = {
        {1, 2},
        {0, 2},
        {0, 1}};

    cout << isEulerCircuit(adj);

    return 0;
}