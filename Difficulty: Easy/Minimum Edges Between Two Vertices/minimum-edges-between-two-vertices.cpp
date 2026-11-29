class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        // code here
        int count=0;
        queue<int> q;
        vector<int> vis(adj.size(),0);
        
        q.push(u);
        vis[u]=1;
        
        while(!q.empty()){
            int len = q.size();
            count++;
            
            while(len--){
                int curr = q.front();
                q.pop();
                
                for(int a: adj[curr]){
                  if(!vis[a]){
                      if(a==v) return count;
                      q.push(a);
                      vis[a]=1;
                  }  
                }
            }
        }
        
        return -1;
    }
};