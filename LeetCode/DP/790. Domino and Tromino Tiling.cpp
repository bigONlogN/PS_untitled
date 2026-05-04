#include <iostream>
#include <string>
#include <algorithm>
#define MOD 1000000007

using namespace std;

class Solution {
public:
    inline int numTilings(int n) {
        // dp[][0]: full, dp[][1]: fill below, dp[][0]: fill upper
        vector<vector<int>> dp(n+3, vector<int>(3, 0));
        dp[1][0] = 1; dp[1][1] = 0; dp[1][2] = 0;
        dp[2][0] = 2; dp[2][1] = 1; dp[2][2] = 1;
        dp[3][0] = 5; dp[3][1] = 2; dp[3][2] = 2;

        for (int i = 4; i < n; i++) {
            dp[i][0] = ((dp[i-1][1] + dp[i-1][2])%MOD + (dp[i-1][0] + dp[i-2][0])%MOD)%MOD; // use two tromino, one vertical domino, two horizen domino
            dp[i][1] = (dp[i-1][2]%MOD + dp[i-2][0]%MOD)%MOD; // one horizen domino, one tromino
            dp[i][2] = (dp[i-1][1]%MOD + dp[i-2][0]%MOD)%MOD; // one horizen domino, one tromino
        }
        if (n > 3) dp[n][0] = ((dp[n-1][1] + dp[n-1][2])%MOD + (dp[n-1][0] + dp[n-2][0])%MOD)%MOD; // use two tromino, one vertical domino, two horizen domino
        return dp[n][0]%MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
