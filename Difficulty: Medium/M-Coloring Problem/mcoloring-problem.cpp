
class Solution {
public:

    // Check whether assigning color to vertex is safe
    bool isSafe(int node, int col,
                vector<vector<int>>& adj,
                vector<int>& colors) {

        for (int neighbour : adj[node]) {

            if (colors[neighbour] == col) {
                return false;
            }
        }

        return true;
    }

    // Try to color vertices one by one
    bool solve(int node, int V, int m,
               vector<vector<int>>& adj,
               vector<int>& colors) {

        // All vertices are successfully colored
        if (node == V) {
            return true;
        }

        // Try all available colors
        for (int col = 1; col <= m; col++) {

            if (isSafe(node, col, adj, colors)) {

                // Assign color
                colors[node] = col;

                // Move to next vertex
                if (solve(node + 1, V, m, adj, colors)) {
                    return true;
                }

                // Backtrack: remove assigned color
                colors[node] = 0;
            }
        }

        return false;
    }

    bool graphColoring(vector<vector<int>>& adj, int m) {

        int V = adj.size();

        vector<int> colors(V, 0);

        return solve(0, V, m, adj, colors);
    }
};
