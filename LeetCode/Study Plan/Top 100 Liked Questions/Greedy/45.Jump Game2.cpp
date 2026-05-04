#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    int jump(vector<int>& nums) {
        int nsize = nums.size(), jump, local_min;
        vector<int> dp(nsize, INT_MAX);
        dp[nsize - 1] = 0;
        for (int i = nsize - 2; i >= 0; i--) {
            jump = nums[i];
            if (!jump) continue;
            if (i + jump >= nsize) jump = nsize - 1 - i;
            local_min = INT_MAX;
            for (int j = i + jump; j >= i + 1; j--) {
                local_min = min(local_min, dp[j]);
                if (!local_min) break;
            }
            dp[i] = local_min == INT_MAX ? INT_MAX : local_min + 1;
        }
        return dp[0];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
}