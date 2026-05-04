#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_set>
#include <bitset>
using namespace std;

// 첫 번재 집을 안털고(dp[0][1] = 0) 마지막 집 안턴/턴 것중 최대값
// 첫 번재 집을 털고(dp[0][1] = nums[0]) 마지막 집 안턴 것
inline int rob(vector<int>& nums) {
    int size = nums.size(), result = 0;
    if (size == 1) return nums[0];
    vector<vector<int>> dp(size, vector<int>(2, 0));
    for (int i = 1; i < size; i++) {
        dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
        dp[i][1] = nums[i] + dp[i-1][0];
    }
    result = max(dp[size-1][0], dp[size-1][1]);

    dp.clear();
    dp.assign(size, vector<int>(2, 0));
    dp[0][1] = nums[0];
    for (int i = 1; i < size; i++) {
        dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
        dp[i][1] = nums[i] + dp[i-1][0];
    }
    result = max(result, dp[size-1][0]);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
