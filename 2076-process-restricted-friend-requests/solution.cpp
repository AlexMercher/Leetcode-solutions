class Solution {
public:
    vector<int> parent,sz;
    int find(int x){
        if(parent[x]==x) return x;
        return parent[x]=find(parent[x]);
    }

    void unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a==b) return;
        if(sz[a]<sz[b]) swap(a,b);
        parent[b]=a;
        sz[a]+=sz[b];
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n,1);
        iota(parent.begin(),parent.end(),0);
        vector<bool> result;
        for(auto& req:requests){
            int u=req[0],v=req[1];
            int a=find(u),b=find(v);
            if(a==b){
                result.push_back(true);
                continue;
            }
            bool allowed=true;
            for(auto& r:restrictions){
                int x=find(r[0]);
                int y=find(r[1]);
                if((x==a && y==b) || (x==b&&y==a)){
                    allowed=false;
                    break;
                }
            }
            if(allowed){
                unite(a,b);
                result.push_back(true);
            }else{
                result.push_back(false);
            }
        }
        return result;
    }
};