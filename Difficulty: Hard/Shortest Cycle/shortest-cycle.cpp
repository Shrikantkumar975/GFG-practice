class Solution {
  public:
    int shortCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        // Code here
        int ans = INT_MAX;

               // BFS from every node
               for (int i = 0; i < V; i++) {
                   vector<int> dist(V, -1);
                   vector<int> parent(V, -1);
                   queue<int> q;

                   q.push(i);
                   dist[i] = 0;

                   while (!q.empty()) {
                       int u = q.front(); q.pop();

                       for (int v : adj[u]) {
                           if (dist[v] == -1) {
                               dist[v] = dist[u] + 1;
                               parent[v] = u;
                               q.push(v);
                           } 
                           // found a back edge (not parent)
                           else if (parent[u] != v) {
                               ans = min(ans, dist[u] + dist[v] + 1);
                           }
                       }
                   }
               }

               return (ans == INT_MAX ? -1 : ans);
    }
};