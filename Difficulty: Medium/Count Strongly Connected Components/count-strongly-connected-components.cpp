class Solution {
  public:
    void dfsFill(int u, const vector<vector<int>> &adj, vector<int> &visited, stack<int> &st) {
        visited[u] = 1;
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfsFill(v, adj, visited, st);
            }
        }
        st.push(u);
    }

    void dfs(int u, const vector<vector<int>> &adjRev, vector<int> &visited) {
        visited[u] = 1;
        for (int v : adjRev[u]) {
            if (!visited[v]) {
                dfs(v, adjRev, visited);
            }
        }
    }

    int countSCC(vector<vector<int>>& adj) {
        int V = adj.size();
        stack<int> st;
        vector<int> visited(V, 0);

        // Step 1: Order vertices by finish time
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                dfsFill(i, adj, visited, st);
            }
        }

        // Step 2: Transpose the graph
        vector<vector<int>> adjRev(V);
        for (int i = 0; i < V; i++) {
            for (int v : adj[i]) {
                adjRev[v].push_back(i);
            }
        }

        // Step 3: Process vertices in reverse finish order
        fill(visited.begin(), visited.end(), 0);
        int scc = 0;

        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (!visited[u]) {
                dfs(u, adjRev, visited);
                scc++;
            }
        }

        return scc;
    }
};
