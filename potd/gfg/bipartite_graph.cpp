#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V)

class Solution
{
public:
    bool isBipartite(vector<vector<int>> &adj)
    {
        int V = adj.size();

        // color[] used to track already colored nodes
        vector<int> color(V, -1);

        // queue for bfs traversal
        queue<int> q;

        // explore all the components
        for (int i = 0; i < V; i++)
        {
            // if node is uncolored
            if (color[i] == -1)
            {
                // assign first color to this node
                q.push(i);
                color[i] = 0;

                // start bfs with this node
                while (!q.empty())
                {
                    int node = q.front();
                    q.pop();

                    // explore all the neighbors
                    for (auto adjNode : adj[node])
                    {
                        // uncolored node -> color this neighbor node with the opposite color
                        if (color[adjNode] == -1)
                        {
                            // color = (1 -> 0) || (0 -> 1)
                            color[adjNode] = 1 - color[node];
                            q.push(adjNode);
                        }

                        // neighbor have same color as the node -> not a bipartite graph
                        else if (color[adjNode] == color[node])
                            return false;
                    }
                }
            }
        }

        // bfs completes without any conflict -> graph is a bipartite graph
        return true;
    }
};

int main()
{
    vector<vector<int>> adj = {{1}, {0, 2}, {1}};
    Solution sol;

    cout << sol.isBipartite(adj);
}