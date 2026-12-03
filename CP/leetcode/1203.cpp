#ifndef GUREKAM
#define GUREKAM
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define vvpii vector<vector<pii>>
#define vvi vector<vector<int>>
#define vvb vector<vector<bool>>
#define uset unordered_set
#define umap unordered_map
#define vi vector<int>
#define pll pair<ll, ll>
#define vll vector<ll>
#define vb vector<bool>
#define umapii unordered_map<int, int>
#define mapii map<int, int>
#define useti unordered_set<int>
#define all(x) x.begin(),x.end()
#define yn(x) cout<<(x?"YES":"NO")<<endl
#define rep(i, n) for(int i = 0; i<n; i++)
#define rep1(i, n) for(int i = 1; i<=n; i++)
#define rev(i, n, step) for(int i = n-1; i>=0; i-= step)

template<typename T>
void amin(T& a, T b){ a = min(a, b); }
template<typename T>
void amax(T& a, T b){ a = max(a, b); }

template<typename T>
T gcd(T a, T b) {
    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;
    while (b) {
        T t = b;
        b = a % b;
        a = t;
    }
    return a;
}

template<typename T>
T lcm(T a, T b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}

vector<int> prime_numbers_upto(int n){
    vector<bool> is_prime(n+1, true);
    vi ans;
    for(int i = 2; i<=n; i++){
        if(!is_prime[i]) continue;
        ans.push_back(i);
        for(int j = i*2; j<=n; j+=i) is_prime[j] = false;
    }
    return ans;
}

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

ll power(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

ll modInverse(ll a, ll mod) {
    return power(a, mod - 2, mod);
}

istream& getInputStream() {
    static ifstream file("input.txt");
    return (file.is_open()? file: cin);
}
#endif

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vi group_assingment(m, -1);
        vvi group_items(n);
        rep(i, n){
            if(group[i] == -1) group[i] = i;
            else{
                if(group_assingment[group[i]] == -1) group_assingment[group[i]] = i;
                group[i] = group_assingment[group[i]];
            }
            group_items[group[i]].push_back(i);
        }      

        vector<vector<int>> graph(n), item_graph(n);
        vi indegree(n);
        vi item_indegree(n);
        vector<unordered_set<int>> before_groups(n);
        rep(i, n){
            int cur_group = group[i];
            for(auto& before_item: beforeItems[i]){
                int before_group = group[before_item];
                if(before_groups[before_group].count(cur_group)) continue;
                if(before_group == cur_group){
                    item_graph[before_item].push_back(i);
                    item_indegree[i]++;
                }
                else{
                    before_groups[before_group].insert(cur_group);
                    graph[before_group].push_back(cur_group);
                    indegree[cur_group]++;
                }
            }
        }
        
        queue<int> q;
        rep(i, n){
            if(indegree[i] == 0) q.push(i);
        }

        vi ans;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            queue<int> item_q;
            for(auto& item: group_items[u]){
                if(item_indegree[item] == 0) item_q.push(item);
            }
            while(!item_q.empty()){
                int u = item_q.front();
                item_q.pop();
                ans.push_back(u);
                for(auto& v: item_graph[u]){
                    item_indegree[v]--;
                    if(item_indegree[v] == 0) item_q.push(v);
                }
            }

            for(auto& v: graph[u]){
                indegree[v]--;
                if(indegree[v] == 0) q.push(v);
            }
        }
        if(ans.size() != n) return {};
        return ans;
    }
};