#include <algorithm>
#include <vector>
#include <climits>
#include <cmath>

using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        int n = s.size();
        vector<vector<bool>> dp(n, vector<bool>(n, false));
        char lc, rc;
        if (s[n-1] == '*') dp[n-1][n-1] = true;
        for (int i = n - 2; i >= 0; i--) {
            if (s[i] == '*') dp[i][i] = true;
            for (int j = i + 1; j < n; j++) {
                lc = s[i], rc = s[j];
                if ((lc == '(' || lc == '*') && (rc == ')' || rc == '*') && (j == i + 1 || dp[i+1][j-1]))
                    dp[i][j] = true;
                for (int k = i; k < j && !dp[i][j]; k++)
                    dp[i][j] = dp[i][k] && dp[k+1][j];
            }
        }
        return dp[0][n-1];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}