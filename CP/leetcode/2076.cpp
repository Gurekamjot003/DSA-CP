#include<bits/stdc++.h>
using namespace std;

class Solution {
    int find_parent(int u, vector<int>& parent){
        if(parent[u] == u) return u;
        return parent[u] = find_parent(parent[u], parent);
    }
    void merge(int p1, int p2, vector<int>& parent, vector<vector<int>>& allowed){
        for(int i = 0; i<parent.size(); i++){
            allowed[p1][i] = allowed[i][p1] = allowed[p1][i] & allowed[p2][i];
        }
        parent[p2] = p1;
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<vector<int>> allowed(n, vector<int>(n, 1));
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        for(auto& r: restrictions){
            allowed[r[0]][r[1]] = allowed[r[1]][r[0]] = 0;
        }
        
        vector<bool> ans(requests.size());
        for(int i = 0; i< requests.size(); i++){
            int p1 = find_parent(requests[i][0], parent), 
                p2 = find_parent(requests[i][1], parent);
            if(!allowed[p1][p2]){
                continue;
            }
            merge(p1, p2, parent, allowed);
            ans[i] = true;
        }
        return ans;
    }
};