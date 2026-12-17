class Solution {
  private:
    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) {
            return node;
        }
        return parent[node] = findParent(parent[node], parent); // path compression
    }

  public:
    bool isTree(int V, vector<vector<int>> &edges) {
        // Condition 1: A tree must have exactly V - 1 edges
        if (edges.size() != V - 1) {
            return false;
        }

        vector<int> parent(V);
        vector<int> rank(V, 0);
        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }

        int components = V;

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            int pu = findParent(u, parent);
            int pv = findParent(v, parent);

            // If u and v are already connected, this edge forms a cycle,
            // is a self-loop (u == v), or is a duplicate edge.
            if (pu == pv) {
                return false;
            }

            // Union by rank
            if (rank[pu] < rank[pv]) {
                parent[pu] = pv;
            } else if (rank[pv] < rank[pu]) {
                parent[pv] = pu;
            } else {
                parent[pv] = pu;
                rank[pu]++;
            }

            components--;
        }

        // Condition 2: All vertices must be in a single connected component
        return components == 1;
    }
};
