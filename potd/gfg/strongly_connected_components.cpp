#include <bits/stdc++.h>
using namespace std;

//! TC is O(V + E)
//! SC is O(V + E)

class Solution
{
    // perform dfs traversal on orginal graph
    void dfs(int node, vector<bool> &vis, vector<vector<int>> &adj, stack<int> &st)
    {
        vis[node] = true;

        for (auto it : adj[node])
        {
            if (!vis[it])
                dfs(it, vis, adj, st);
        }

        // store the nodes in decreasing order of finish time
        st.push(node);
    }

    // perform dfs traversal to count the no. of scc
    void dfs3(int node, vector<bool> &vis, vector<vector<int>> &adjT)
    {
        vis[node] = true;

        for (int it : adjT[node])
        {
            if (!vis[it])
                dfs3(it, vis, adjT);
        }
    }

public:
    int kosaraju(vector<vector<int>> &adj)
    {
        int v = adj.size();

        // track visited nodes
        vector<bool> vis(v, false);

        // stack used for sorting the nodes based on the decreasing order of the finish time ofnodes(time at which the dfs finishes exploring a node completely)
        stack<int> st;

        // perforom dfs on the original graph and record the finish time
        for (int i = 0; i < v; i++)
        {
            if (!vis[i])
                dfs(i, vis, adj, st);
        }

        // reverse all the edges of the graph(it -> i)
        vector<vector<int>> adjT(v);
        for (int i = 0; i < v; i++)
        {

            vis[i] = false;

            for (auto it : adj[i])
            {
                adjT[it].push_back(i);
            }
        }

        // perform dfs on the transposed graph based on the decreasing order of finish time
        int scc = 0;
        while (!st.empty())
        {
            int it = st.top();
            st.pop();

            // each dfs call gives us one scc
            if (!vis[it])
            {
                scc++;
                dfs3(it, vis, adjT);
            }
        }

        return scc;
    }
};

int main()
{
    vector<vector<int>> adj = {{1}, {2}, {0, 3}, {4}, {3, 5}, {}};
    Solution sol;
    cout << sol.kosaraju(adj);
}