#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

class Solution
{
    int maxDist = 0, farthestNode = 0;

    void dfs(int node, int parent, int currDist, vector<vector<int>> &adj)
    {
        // update maxDist anf farthest reachable node
        if (currDist > maxDist)
        {
            maxDist = currDist;
            farthestNode = node;
        }

        // visit the neighbors if it is not a parent
        for (int neighbor : adj[node])
        {
            if (neighbor != parent)
                dfs(neighbor, node, currDist + 1, adj);
        }
    }

public:
    int diameter(vector<vector<int>> &adj)
    {
        // 1st dfs to find the farthest node reachable from node 0
        maxDist = 0;
        dfs(0, -1, 0, adj);

        // 2nd dfs to find the true diamater by running dfs from farthest node
        maxDist = 0;
        dfs(farthestNode, -1, 0, adj);

        return maxDist;
    }
};

int main()
{
    vector<vector<int>> adj = {{1, 4}, {0, 3, 2}, {1, 5}, {1}, {0}, {2}};

    Solution sol;
    cout << sol.diameter(adj);
}