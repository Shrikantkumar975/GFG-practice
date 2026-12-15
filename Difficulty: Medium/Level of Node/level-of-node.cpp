class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        // code here
        int ans = -1;
        
        queue<int> q;
        vector<int> vis(adj.size(),0);
        
        q.push(0);
        vis[0]=1;
        
        int lvl = 0;
        
        while(!q.empty()){
            
            int siz = q.size();
            
            while(siz--){
                int curr = q.front();
                q.pop();
                if(curr==x) return lvl;
                
                for(auto a: adj[curr]){
                    if(vis[a]==1) continue;
                    
                    q.push(a);
                    vis[a]=1;
                }
            }
            
            lvl++;
        }
        
        return ans;
    }
};