#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

class Solution {
public:
    inline bool isInterleave(string s1, string s2, string s3) {
        int n1 = s1.length(), n2 = s2.length(), n3 = s3.length(), n = max(n1, n2);
        if (n1 + n2 != n3) return false;
        char cur;
        vector<vector<bool>> dp(n1 + 1, vector<bool>(n2 + 1, false));
        dp[0][0] = true; // empty s1 + empty s2 == empty s3
        for (int i = 1; i <= n; i++) { // s1 -> s3, s2 -> s3 check
            if (i <= n1 && dp[i - 1][0] && s1[i-1] == s3[i-1]) dp[i][0] = true;
            if (i <= n2 && dp[0][i - 1] && s2[i-1] == s3[i-1]) dp[0][i] = true;
        }
        for (int i = 1; i <= n1; i++)
            for (int j = 1; j <= n2; j++) {
                cur = s3[i + j - 1];
                if ((cur == s1[i-1] && dp[i-1][j]) || (cur == s2[j-1] && dp[i][j-1])) { dp[i][j] = true; }
                // if (i + j == n3) return dp[i][j];
            }
        return dp[n1][n2];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}