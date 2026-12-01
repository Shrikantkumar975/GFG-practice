class Solution {
  public:
    bool bfs(vector<vector<int>>&mpp,vector<bool>&visited,int u,int parent){
        queue<pair<int,int>> q;
        q.push({u,parent});
        visited[u]=true;
        
        while(!q.empty()){
            auto [a,b] = q.front();
            q.pop();
            
            for(int &v: mpp[a]){
                if(visited[v] && v==b) continue;
                
                if(visited[v] && v!=b) return true;
                
                visited[v]=true;
                q.push({v,a});
            }
        }
        return false;
    }
  
    bool isCycle(vector<vector<int>>& adj) {
        
        vector<bool> visited(adj.size(),false);
        
        for(int i=0;i<adj.size();i++){
            if(!visited[i] && bfs(adj,visited,i,-1)){
                return true;
            }
        }
        
        return false;
        
    }
};