class Solution {
    int timer = 0;

    void dfs(int u, int parent,
             const vector<vector<int>>& adj,
             vector<int>& tin,
             vector<int>& low,
             vector<vector<int>>& bridges) {
        tin[u] = low[u] = ++timer;

        for (int v : adj[u]) {
            if (v == parent) continue;

            if (tin[v] == 0) {
                dfs(v, u, adj, tin, low, bridges);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) {
                    bridges.push_back({u, v});
                }
            } else {
                low[u] = min(low[u], tin[v]);
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        vector<vector<int>> adj(n);
        for (const auto& edge : connections) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<int> tin(n, 0), low(n, 0);
        vector<vector<int>> bridges;

        for (int i = 0; i < n; ++i) {
            if (tin[i] == 0) {
                dfs(i, -1, adj, tin, low, bridges);
            }
        }
        return bridges;
    }
};