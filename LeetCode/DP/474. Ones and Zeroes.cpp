#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        int ss = strs.size(), zero, one;
        // int dp[zeros][ones] = max subset number
        vector<vector<vector<int>>> dp(ss + 1, vector<vector<int>>(m + 1, vector<int>(n + 1, 0)));
        for (int i = 1; i <= ss; i++) {
            zero = 0; one = 0;
            for (int j = 0; j < strs[i-1].length(); j++) strs[i-1][j] == '0' ? zero++ : one++;

            for (int zl = 0; zl <= m; zl++)
                for (int ol = 0; ol <= n; ol++) {
                    dp[i][zl][ol] = dp[i-1][zl][ol];
                    if (zl >= zero && ol >= one) dp[i][zl][ol] = max(dp[i][zl][ol], dp[i-1][zl-zero][ol-one] + 1);
                }
        }
        return dp[ss][m][n];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
