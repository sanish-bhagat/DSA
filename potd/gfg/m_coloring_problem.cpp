#include <bits/stdc++.h>
using namespace std;

//! TC is O(v * m ^ v)
//! SC is O(V)

class Solution
{
    // checks for the color of neighbors of the node
    bool isSafe(int node, int col, vector<int> &color, vector<vector<int>> &adj)
    {
        for (auto v : adj[node])
        {
            // neighbors have same color -> return false
            if (color[v] != -1 && color[v] == col)
                return false;
        }

        // no neighbor have same color
        return true;
    }

    bool canColor(int node, vector<int> &color, vector<vector<int>> &adj, int m)
    {
        // all nodes have been colored
        if (node == color.size())
            return true;

        // try every color
        for (int col = 0; col < m; col++)
        {
            // safe to color the curr node using curr color ->
            // adjacent neighbors have different colors
            if (isSafe(node, col, color, adj))
            {
                // color the curr node
                color[node] = col;

                // recurse for next nodes
                if (canColor(node + 1, color, adj, m))
                    return true;

                // backtrack
                color[node] = -1;
            }
        }

        // not possible to color
        return false;
    }

public:
    bool graphColoring(vector<vector<int>> &adj, int m)
    {
        int v = adj.size();

        // keep track of color of nodes
        vector<int> color(v, -1);

        return canColor(0, color, adj, m);
    }
};

int main()
{
    int m = 3;
    vector<vector<int>> adj = {{1, 3, 2}, {0, 3}, {3, 0}, {1, 2, 0}};

    Solution sol;
    cout << sol.graphColoring(adj, m);
}