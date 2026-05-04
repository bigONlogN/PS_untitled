#include <iostream>
#include <string>
#include <algorithm>
#include <climits>
#define MOD 1000000007

using namespace std;

class Solution {
public:
    inline int countGoodStrings(int low, int high, int zero, int one) {
        // dp[길이][0], dp[길이][1]
        // 길이 정순 순회, dp[i][0] = dp[i-zero][0], dp[i][1] = dp[i-one][1]
        // result = dp[high][0~1] - dp[low-1][0~1]
        int minNum = min(zero, one), result;
        vector<vector<int>> dp(high + 1, vector<int>(2, 0));
        dp[zero][0] = 1; // use zero, one step
        dp[one][1] = 1; // use one, one step
        for (int i = minNum; i <= high; i++) {
            if (!dp[i][0] && i-zero >= 0) dp[i][0] = (dp[i-zero][0] + dp[i-zero][1] + 1)%MOD; // this zero step
            if (!dp[i][1] && i-one >= 0) dp[i][1] = (dp[i-one][0] + dp[i-one][1] + 1)%MOD; // this one step
        }
        result = ((dp[high][0] - dp[low-1][0]) + (dp[high][1] - dp[low-1][1])) % MOD;
        return result < 0 ? result + MOD : result; // 오버플로우 보정
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
