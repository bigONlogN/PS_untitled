#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
public:
    inline int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size(), m = nums2.size(), result = 0;
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                if (nums1[i-1] == nums2[j-1]) dp[i][j] = dp[i-1][j-1] + 1; // i to j connect (i and j both must not used)
                else dp[i][j] = max(dp[i-1][j], dp[i][j-1]); // i to j not connect (we don't connect i and j line, so i or j can be used previous, i-1 and j or i and j-1)
                result = max(result, dp[i][j]);
            }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
