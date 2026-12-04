
class Solution {
public:

    bool dfs(int node, vector<vector<int>>& adj,
             vector<int>& vis, vector<int>& pathVis) {

        // Mark current node as visited
        vis[node] = 1;
        pathVis[node] = 1;

        // Visit all neighbours
        for (int neighbour : adj[node]) {

            // If neighbour is not visited
            if (!vis[neighbour]) {

                if (dfs(neighbour, adj, vis, pathVis)) {
                    return true;
                }
            }

            // If neighbour is already in current path
            else if (pathVis[neighbour]) {
                return true;
            }
        }

        // Remove node from current DFS path
        pathVis[node] = 0;

        return false;
    }

    bool isCyclic(vector<vector<int>>& adj) {

        int V = adj.size();

        vector<int> vis(V, 0);
        vector<int> pathVis(V, 0);

        // Check every connected component
        for (int i = 0; i < V; i++) {

            if (!vis[i]) {

                if (dfs(i, adj, vis, pathVis)) {
                    return true;
                }
            }
        }

        return false;
    }
};
