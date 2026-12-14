#include <vector>
#include <stack>

using namespace std;

class Solution {
  private:
    void dfs1(int u, vector<vector<int>>& adj, vector<bool>& vis, stack<int>& st) {
        vis[u] = true;
        for (int v : adj[u]) {
            if (!vis[v]) {
                dfs1(v, adj, vis, st);
            }
        }
        st.push(u);
    }

    void dfs2(int u, vector<vector<int>>& revAdj, vector<int>& sccId, int id) {
        sccId[u] = id;
        for (int v : revAdj[u]) {
            if (sccId[v] == -1) {
                dfs2(v, revAdj, sccId, id);
            }
        }
    }

  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), revAdj(n + 1);
        for (const auto& gate : gates) {
            adj[gate[0]].push_back(gate[1]);
            revAdj[gate[1]].push_back(gate[0]);
        }

        // Step 1: Order vertices by finish time
        stack<int> st;
        vector<bool> vis(n + 1, false);
        for (int i = 1; i <= n; ++i) {
            if (!vis[i]) {
                dfs1(i, adj, vis, st);
            }
        }

        // Step 2: Find SCCs using the transposed graph
        vector<int> sccId(n + 1, -1);
        int sccCount = 0;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (sccId[u] == -1) {
                dfs2(u, revAdj, sccId, sccCount++);
            }
        }

        // Step 3: Compute out-degrees of each SCC in the condensation DAG
        vector<int> outDegree(sccCount, 0);
        vector<int> sccSize(sccCount, 0);

        for (int u = 1; u <= n; ++u) {
            sccSize[sccId[u]]++;
            for (int v : adj[u]) {
                if (sccId[u] != sccId[v]) {
                    outDegree[sccId[u]]++;
                }
            }
        }

        // Step 4: Check for a unique sink SCC (out-degree == 0)
        int sinkCount = 0;
        int ans = 0;
        for (int i = 0; i < sccCount; ++i) {
            if (outDegree[i] == 0) {
                sinkCount++;
                ans = sccSize[i];
            }
        }

        return (sinkCount == 1) ? ans : 0;
    }
};