#include <bits/stdc++.h>
using namespace std;

//! TC is O((V + E) log V)
//! SC is O(V + E)

vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest)
{
    int V = adj.size();

    vector<int> dist(V + 1, INT_MAX);

    // min heap --> {dist, vertex}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // perform reverse dijikstra -> from dest to src
    dist[dest] = 0;
    pq.push({0, dest});

    while (!pq.empty())
    {
        auto top = pq.top();
        pq.pop();

        int d = top.first;
        int node = top.second;

        if (d > dist[node])
            continue;

        // adj[node - 1] -> store the neighbors of the node
        for (auto e : adj[node - 1])
        {
            int v = e[0], wt = e[1];

            // relax the edge
            if (dist[node] + wt < dist[v])
            {
                dist[v] = dist[node] + wt;
                pq.push({dist[v], v});
            }
        }
    }

    // no path exists from src to dest
    if (dist[src] == INT_MAX)
        return {-1};

    // construct the lexicographically shortest path
    vector<int> path = {src};
    int node = src;

    while (node != dest)
    {
        int nextNode = -1;

        for (auto e : adj[node - 1])
        {
            int v = e[0], wt = e[1];

            // check if this edge on a smallest path
            if (dist[v] != INT_MAX && dist[node] == dist[v] + wt)
            {
                // pick the smallest node
                if (nextNode == -1 || v < nextNode)
                    nextNode = v;
            }
        }

        node = nextNode;
        path.push_back(node);
    }

    return path;
}

int main()
{
    // adj[i] stores {neighbor, weight} of node i + 1.
    vector<vector<vector<int>>> adj = {{{2, 2}, {4, 1}},
                                       {{1, 2}, {5, 5}, {3, 4}},
                                       {{2, 4}, {4, 3}, {5, 1}},
                                       {{1, 1}, {3, 3}},
                                       {{2, 5}, {3, 1}}};

    int src = 1, dest = 5;

    vector<int> res = shortestPath(adj, src, dest);

    // Print the path.
    cout << "[";
    for (int i = 0; i < res.size(); i++)
    {
        cout << res[i];
        if (i + 1 != res.size())
            cout << ", ";
    }
    cout << "]" << endl;

    return 0;
}