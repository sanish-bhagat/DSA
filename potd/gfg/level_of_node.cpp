#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

int nodeLevel(vector<vector<int>> &adj, int x)
{
    int V = adj.size();

    // keep track of no. of edges required to reach node from src node 0
    vector<int> dist(V, INT_MAX);

    // queue for bfs traversal
    queue<int> q;

    q.push(0);
    dist[0] = 0;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        // node reachable -> return the level
        if (u == x)
            return dist[u];

        // visit the connected neighbors
        for (int v : adj[u])
        {
            if (dist[v] > dist[u] + 1)
            {
                q.push(v);
                dist[v] = dist[u] + 1;
            }
        }
    }

    return dist[x] == INT_MAX ? -1 : dist[x];
}

int main()
{
    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0, 4}, {1}, {2}};
    int x = 4;

    cout << nodeLevel(adj, x);
}