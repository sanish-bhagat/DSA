#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

int minEdges(vector<vector<int>> &adj, int u, int v)
{
    // queue for bfs traversal
    queue<int> q;

    // min dist to reach node from u
    vector<int> dist(adj.size(), INT_MAX);

    // start from the source node
    q.push(u);
    dist[u] = 0;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        // reached the dest
        if (node == v)
            return dist[node];

        // explore the neighbors and try to minimise the dist
        for (int neighbor : adj[node])
        {
            if (dist[node] + 1 < dist[neighbor])
            {
                q.push(neighbor);
                dist[neighbor] = dist[node] + 1;
            }
        }
    }

    // dest node not reachable
    return -1;
}

int main()
{
    vector<vector<int>> adj = {{1}, {0, 2}, {1, 3}, {2, 4, 5}, {3, 5}, {4, 3}};
    int u = 2, v = 5;

    cout << minEdges(adj, u, v);
}