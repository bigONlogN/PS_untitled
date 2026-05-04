#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
public:
    inline int longestSubsequence(vector<int>& arr, int difference) {
        unordered_map<int, int> dp;
        int result = 0;
        for (const int& num : arr) {
            dp[num] = dp[num - difference] + 1;
            result = max(result, dp[num]);
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
