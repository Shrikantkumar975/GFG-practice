class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = adj.size();
        if (V == 1) return {0};

        vector<int> degree(V, 0);
        queue<int> q;

        // Compute degrees directly from adj and push leaf nodes
        for (int i = 0; i < V; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = V;

        // Trim leaves layer by layer until 1 or 2 centroids remain
        while (remaining > 2) {
            int size = q.size();
            remaining -= size;

            while (size--) {
                int node = q.front();
                q.pop();

                for (int nbr : adj[node]) {
                    degree[nbr]--;
                    if (degree[nbr] == 1) {
                        q.push(nbr);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }

        return ans;
    }
};