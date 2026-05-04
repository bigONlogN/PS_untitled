#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size(), price;
        vector<int> buy(n + 1, 0);
        vector<int> sell(n + 1, 0);
        buy[0] = -prices[0];

        for (int i = 1; i <= n; i++) {
            price = prices[i - 1];
            buy[i] = max(buy[i-1], sell[i-1] - price);
            sell[i] = max(sell[i-1], buy[i-1] + price - fee);
        }
        return max(buy[n], sell[n]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
