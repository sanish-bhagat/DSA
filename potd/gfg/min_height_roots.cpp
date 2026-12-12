#include <bits/stdc++.h>
using namespace std;

//! TC is O(V)
//! SC is O(V)

vector<int> findMinHeight(vector<vector<int>> &adj)
{
    int V = adj.size();

    // base case -> less than 2 nodes -> return them as the centroids(roots)
    if (V < 2)
    {
        vector<int> centroids;

        for (int i = 0; i < V; i++)
            centroids.push_back(i);

        return centroids;
    }

    // find the degree of every vertex
    vector<int> deg(V, 0);
    for (int i = 0; i < V; i++)
        deg[i] = adj[i].size();

    // intialise the first layer of leaves
    queue<int> leaves;
    for (int i = 0; i < V; i++)
    {
        if (deg[i] == 1)
            leaves.push(i);
    }

    int remNodes = V;

    // keep processing until 2 nodes are left
    while (remNodes > 2)
    {
        int leafNodes = leaves.size();
        remNodes -= leafNodes;

        // remove the leaf nodes and decrement the degree of the connected
        // neighbors
        for (int i = 0; i < leafNodes; i++)
        {
            int u = leaves.front();
            leaves.pop();

            for (int neighbor : adj[u])
            {
                deg[neighbor]--;

                if (deg[neighbor] == 1)
                    leaves.push(neighbor);
            }
        }
    }

    // resultant centroids(roots)
    vector<int> centroids;
    while (!leaves.empty())
    {
        centroids.push_back(leaves.front());
        leaves.pop();
    }

    return centroids;
}

int main()
{
    int V = 5;
    vector<vector<int>> adj = {{2}, {2}, {0, 1, 3}, {2, 4}, {3}};

    vector<int> result = findMinHeight(adj);

    for (int r : result)
        cout << r << " ";
    cout << endl;

    return 0;
}