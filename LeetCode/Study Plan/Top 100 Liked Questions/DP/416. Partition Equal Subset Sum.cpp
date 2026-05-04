#include <iostream>
#include <stack>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n = nums.size(), sum = 0, cur;
        for (int i = 0; i < n; i++) sum += nums[i];
        if (sum % 2 == 1) return false;
        sum /= 2;
        vector<vector<int>> dp(n+1, vector<int>(sum+1, 0));
        dp[0][0] = true;
        for (int i = 1; i <= n; i++) {
            cur = nums[i-1];
            for (int s = 0; s <= sum; s++)
                dp[i][s] = dp[i-1][s] || (s >= cur && dp[i-1][s - cur]);
        }
        return dp[n][sum];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}