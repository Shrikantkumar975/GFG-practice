class Solution {
  public:
    int dijkstra(int src, int dest, int V, const vector<vector<vector<int>>>& adj) {
            vector<int> dist(V, INT_MAX);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[src] = 0;
            pq.push({0, src});

            while (!pq.empty()) {
                int d = pq.top().first;
                int u = pq.top().second;
                pq.pop();

                if (d > dist[u]) continue;
                if (u == dest) return d;

                for (const auto& edge : adj[u]) {
                    int v = edge[0];
                    int w = edge[1];

                    // Temporarily ignore the direct edge between src and dest
                    if ((u == src && v == dest) || (u == dest && v == src)) {
                        continue;
                    }

                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        pq.push({dist[v], v});
                    }
                }
            }

            return INT_MAX;
        }

      public:
        int findMinCycle(vector<vector<vector<int>>>& adj) {
            int V = adj.size();
            int minCycle = INT_MAX;

            for (int u = 0; u < V; ++u) {
                for (const auto& edge : adj[u]) {
                    int v = edge[0];
                    int w = edge[1];

                    // Process each undirected edge once
                    if (u < v) {
                        int shortestPath = dijkstra(u, v, V, adj);
                        if (shortestPath != INT_MAX) {
                            minCycle = min(minCycle, shortestPath + w);
                        }
                    }
                }
            }

            return minCycle;
        }
};