#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;



int maxProfit(vector<int>& prices) {
    int size = prices.size(), buy[5000] = { -prices[0], 0, } , sell[5000] = { 0 }, cool[5000] = { 0 };
    for (int i = 1; i < size; i++) {
        buy[i] = max(buy[i-1], cool[i-1] - prices[i]);
        sell[i] = buy[i-1] + prices[i];
        cool[i] = max(cool[i-1], sell[i-1]);
    }
    return max(sell[size-1], cool[size-1]);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
