#include<bits/stdc++.h>
using namespace std;

class Cashier {
    unordered_map<int, int> price;
    int n, discount, cust;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discount(discount), cust(0) {
        price.clear();
        for(int i = 0; i<products.size(); i++){
            price[products[i]] = prices[i];
        }

    }
    
    double getBill(vector<int> product, vector<int> amount) {
        int ans = 0;
        for(int i = 0; i<product.size(); i++){
            ans += price[product[i]]*amount[i];
        }
        cust++;
        if(cust == n){
            cust = 0;
            return double(ans)*(1-(discount/100.0));
        }
        return ans;
    }
};

