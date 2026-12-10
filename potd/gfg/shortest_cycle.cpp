#include <bits/stdc++.h>
using namespace std;

int bfs(int start, vector<vector<int>> &adj)
{
    int V = adj.size();
    int ans = INT_MAX;

    // dist -> stores no. of min edges from start to curr vertex
    // par -> stores the previous vertex(to avoid counting the same edge twice)
    vector<int> dist(V, INT_MAX), par(V, -1);
    dist[start] = 0;

    queue<int> q;
    q.push(start);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        // explore the neighbors
        for (int child : adj[u])
        {
            // vertex not visited yet
            if (dist[child] == INT_MAX)
            {
                dist[child] = dist[u] + 1;
                par[child] = u;
                q.push(child);
            }

            // if vertext already visited and not the parent -> cycle exists
            else if (par[child] != u && par[u] != child)
                ans = min(ans, dist[u] + dist[child] + 1);
        }
    }

    return ans;
}

//! TC is O(V * (V + E));
//! SC is O(V)

int shortCycle(vector<vector<int>> &adj)
{
    int V = adj.size();
    int ans = INT_MAX;

    // perform bfs and try to find the shortest cycle
    for (int i = 0; i < V; i++)
        ans = min(ans, bfs(i, adj));

    // no cycle present
    if (ans == INT_MAX)
        return -1;

    return ans;
}

int main()
{
    vector<vector<int>> adj = {{5, 6}, {5, 6, 4}, {6, 3}, {2, 4}, {3, 1}, {0, 1}, {0, 1, 2}};
    cout << shortCycle(adj);
}