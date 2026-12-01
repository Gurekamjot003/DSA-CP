#include<bits/stdc++.h>
using namespace std;

#define ll long long
ll lcm(int a, int b){
    return 1ll*a/gcd(a,b)*b;
}
const ll MAXN = 2e9;
ll get_max_div(int a, int n){
    return n - n%a;
}
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        
        ll left = min(a, min(b,c)), right = MAXN;

        while(left<=right){
            ll mid = (left+right)/2;
            // we are finding nums <= mid div by a, b or c
            ll count = mid/a + mid/b + mid/c - mid/lcm(a, b) - mid/lcm(b, c) - mid/lcm(a, c) + mid/lcm(a, lcm(b, c));
            ll last =  max(get_max_div(a, mid), max(get_max_div(b, mid), get_max_div(c, mid)));
            if(count == n) return last;
            if(count<n) left = mid+1;
            else right = mid-1;
        }
        return lcm(a,c);        
    }
};