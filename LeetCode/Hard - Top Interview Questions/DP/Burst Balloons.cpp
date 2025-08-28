#include <iostream>
#include <vector>
#include <string>
using namespace std;

int recur(const vector<int>& nums, int dp[][302], int l, int r) {
    if (l > r) return 0;
    if (dp[l][r]) return dp[l][r];
    int coins;
    for (int i = l; i <= r; i++) {
        coins = nums[l-1] * nums[i] * nums[r + 1];
        coins += recur(nums, dp, l, i - 1) + recur(nums, dp, i + 1, r);
        dp[l][r] = max(dp[l][r], coins);
    }
    return dp[l][r];
}

int dynamic(const vector<int>& nums, int dp[][302], int from, int to) {
    for (int l = to; l >= from; l--) // 가장 좁은 범위인 l이 큰 수부터
        for (int r = l; r <= to; r++) // 가장 좁은 범위인 l부터 구간끝까지
            for (int lastBoom = l; lastBoom <= r; lastBoom++) { // 마지막 터트리는 인덱스를 l ~ r 순회
                int coins = nums[l-1] * nums[lastBoom] * nums[r + 1];
                coins += dp[l][lastBoom-1] + dp[lastBoom+1][r];
                dp[l][r] = max(dp[l][r], coins);
            }
    return dp[from][to];
}

int maxCoins(vector<int>& nums) {
    int dp[302][302];
    fill(&dp[0][0], &dp[0][0] + (302 * 302), 0);
    nums.insert(nums.begin(), 1);
    nums.push_back(1);
    return dynamic(nums, dp, 1, nums.size()-2);  // recur(nums, dp, 1, nums.size() - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
