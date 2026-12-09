#include <bits/stdc++.h>
using namespace std;

int dijikstra(int V, vector<vector<vector<int>>> &adj, int src, int dest)
{
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;

    // min heap -> {dist, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, src});

    while (!pq.empty())
    {
        auto top = pq.top();
        pq.pop();

        int d = top.first;
        int u = top.second;

        if (d > dist[u])
            continue;

        // explore every neighbor
        for (auto neighbor : adj[u])
        {
            int v = neighbor[0];
            int w = neighbor[1];

            // skip the ignored edge
            if ((u == src && v == dest) || (u == dest && v == src))
                continue;

            // relax the edge
            if (dist[v] > dist[u] + w)
            {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist[dest];
}

//! TC is O(E * (V + E) log V)
//! SC is O(V + E)

int findMinCycle(vector<vector<vector<int>>> &adj)
{
    int V = adj.size();
    int mini = INT_MAX;

    for (int u = 0; u < V; u++)
    {
        for (auto neighbor : adj[u])
        {
            int v = neighbor[0];
            int w = neighbor[1];

            // process every undirected edge only once
            if (u < v)
            {
                int dist = dijikstra(V, adj, u, v);

                if (dist != INT_MAX)
                    mini = min(mini, dist + w);
            }
        }
    }

    return mini;
}

int main()
{
    vector<vector<vector<int>>> adj(5);

    adj[0] = {{1, 2}, {4, 3}};
    adj[1] = {{0, 2}, {2, 2}, {3, 1}, {4, 1}};
    adj[2] = {{1, 2}, {3, 4}};
    adj[3] = {{1, 1}, {2, 4}};
    adj[4] = {{1, 1}, {0, 3}};

    cout << findMinCycle(adj) << endl;

    return 0;
}