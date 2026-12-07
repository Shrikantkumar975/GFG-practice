class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        vector<int> dist(V, INT_MAX);
                dist[src] = 0;

                // At most k intermediate nodes means at most k + 1 edges
                for (int i = 0; i <= k; i++) {
                    // Use a temporary vector so updates don't cascade within the same iteration
                    vector<int> temp = dist;

                    for (const auto& edge : edges) {
                        int u = edge[0];
                        int v = edge[1];
                        int w = edge[2];

                        // If u is reachable, check if going through u offers a cheaper path to v
                        if (dist[u] != INT_MAX && dist[u] + w < temp[v]) {
                            temp[v] = dist[u] + w;
                        }
                    }

                    dist = temp;
                }

                return dist[dst] == INT_MAX ? -1 : dist[dst];
        
    }
};