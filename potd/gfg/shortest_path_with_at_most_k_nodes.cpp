#include <iostream>
#include <vector>
using namespace std;

//! TC is O(k * E)
//! SC is O(V)

int findCheapestCost(int V, vector<vector<int>> &edges, int src, int dst, int k)
{
    const int maxCost = 1000000;

    // Vector for storing minimum cost
    vector<int> cost(V, maxCost);

    cost[src] = 0;

    // Relax all edges at most k + 1 times
    for (int i = 0; i <= k; i++)
    {
        vector<int> curr = cost;

        for (auto &edge : edges)
        {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];

            // If source node is reachable
            if (cost[u] != maxCost)
            {
                // Relax the edge
                curr[v] = min(curr[v], cost[u] + wt);
            }
        }

        cost = curr;
    }

    // If destination is unreachable
    if (cost[dst] == maxCost)
        return -1;

    return cost[dst];
}

int main()
{
    int V = 6;

    vector<vector<int>> edges = {{0, 1, 10}, {1, 2, 20}, {2, 5, 30}, {1, 3, 10}, {3, 4, 10}, {4, 5, 10}};

    int src = 0;
    int dst = 5;
    int k = 2;

    cout << findCheapestCost(V, edges, src, dst, k) << endl;

    return 0;
}