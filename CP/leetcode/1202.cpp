#include<bits/stdc++.h>
using namespace std;

class Solution {
    vector<int> parent, sz;
    vector<vector<int>> freq;
    int n;
    void merge(int a, int b){
        int pa = get_parent(a), pb = get_parent(b);
        if(pa == pb) return;
        if(sz[pa] < sz[pb]){
            parent[pa] = pb;
            sz[pb] += sz[pa];
            for(int i = 0; i<26; i++){
                freq[pb][i] += freq[pa][i];
            }
        }
        else{
            parent[pb] = pa;
            sz[pa] += sz[pb];
            for(int i = 0; i<26; i++){
                freq[pa][i] += freq[pb][i];
            }
        }
    }
    int get_parent(int a){
        if(parent[a] == a) return a;
        return parent[a] = get_parent(parent[a]);
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        n = s.size();
        parent = vector<int>(n);
        sz = vector<int>(n,1);
        iota(parent.begin(), parent.end(), 0);
        freq = vector<vector<int>>(n, vector<int>(26));
        for(int i = 0; i<n; i++){
            freq[i][s[i]-'a']++;
        }
        
        for(auto& p: pairs){
            merge(p[0], p[1]);
        }

        for(int i = 0; i<n; i++){
            int group = get_parent(i);
            char cur;
            for(int j = 0; j<26; j++){
                if(freq[group][j]){
                    cur = j+'a';
                    freq[group][j]--;
                    break;
                }
            }
            s[i] = cur;
        }
        return s;

    }
};