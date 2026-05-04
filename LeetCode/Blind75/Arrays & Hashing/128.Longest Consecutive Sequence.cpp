class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        int size = nums.size(), now, result = 0;
        sort(nums.begin(), nums.end());
        unordered_map<int, int> dp;
        for (int i = 0; i < size; i++) {
            now = nums[i];
            dp[now] = dp[now-1] + 1;
            result = max(result, dp[now]);
        }
        return result;
    }
};