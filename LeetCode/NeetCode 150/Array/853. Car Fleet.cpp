#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    int minCost(vector<vector<int>>& costs) {
        int n = costs.size(), c2, c3;
        // costs[i][0]: i-red, costs[i][1]: i-blue, costs[i][2]: i-green
        vector<vector<int>> dp(n + 1, vector<int>(3, 0));
        for (int i = 0; i < 3; i++) dp[1][i] = costs[0][i];
        for (int i = 2; i <= n; i++)
            for (int c = 0; c < 3; c++) {
                c2 = (c + 1) % 3, c3 = (c + 2) % 3;
                dp[i][c] = min(dp[i - 1][c2], dp[i - 1][c3]) + costs[i-1][c];
            }
        return min({dp[n][0], dp[n][1], dp[n][2]});
    }
};

int main(int argc, const char *argv[]) {
    Solution s;
}
