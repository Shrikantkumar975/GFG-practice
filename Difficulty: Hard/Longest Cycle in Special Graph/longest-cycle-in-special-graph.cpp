class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        // vis[i] stores the global step timestamp when node i was first visited
        vector<int> vis(V, 0);
        int maxLen = -1;
        int timer = 1;

        for (int i = 0; i < V; i++) {
            if (vis[i] != 0) continue;

            int startTime = timer;
            int curr = i;

            // Follow the single outgoing path until dead-end or visited node
            while (curr != -1 && vis[curr] == 0) {
                vis[curr] = timer++;
                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }

            // If we hit a node visited in the CURRENT traversal (vis[curr] >= startTime),
            // we found a cycle. Nodes with vis[curr] < startTime belong to earlier paths.
            if (curr != -1 && vis[curr] >= startTime) {
                maxLen = max(maxLen, timer - vis[curr]);
            }
        }

        return maxLen;
    }
};