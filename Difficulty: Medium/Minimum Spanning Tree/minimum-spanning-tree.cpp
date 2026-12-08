class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        // code here
        int V = adj.size();
                vector<bool> inMST(V, false);

                // Min-heap storing pairs of {edge_weight, vertex}
                priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

                // Start from vertex 0 with weight 0
                pq.push({0, 0});
                int mstWeight = 0;

                while (!pq.empty()) {
                    int wt = pq.top().first;
                    int u = pq.top().second;
                    pq.pop();

                    // Skip if vertex is already included in the MST
                    if (inMST[u]) continue;

                    // Include vertex in MST and add edge weight
                    inMST[u] = true;
                    mstWeight += wt;

                    // Push all unvisited adjacent vertices into the min-heap
                    for (const auto &edge : adj[u]) {
                        int v = edge[0];
                        int edgeWt = edge[1];
                        if (!inMST[v]) {
                            pq.push({edgeWt, v});
                        }
                    }
                }

                return mstWeight;
    }
};