#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    int minCostII(vector<vector<int>>& costs) {
        int n = costs.size(), k = costs[0].size(), roc, result = INT_MAX;
        // costs[i][0]: i-red, costs[i][1]: i-blue, costs[i][2]: i-green
        vector<vector<int>> dp(n + 1, vector<int>(k, 0));
        for (int i = 0; i < k; i++) dp[1][i] = costs[0][i];

        for (int i = 2; i <= n; i++)
            for (int c = 0; c < k; c++) {
                int minPrev = INT_MAX;
                for (int oc = c + 1; oc < c + k; oc++) {
                    roc = oc % k;
                    minPrev = min(minPrev, dp[i-1][roc]);
                }
                dp[i][c] = minPrev + costs[i-1][c];
            }

        for (int i = 0; i < k; i++) result = min(result, dp[n][i]);
        return result;
    }
};

int main(int argc, const char *argv[]) {
    Solution s;
}
