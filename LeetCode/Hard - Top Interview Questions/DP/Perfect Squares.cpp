#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
using namespace std;

int numSquares(int n) {
    int root = sqrt(n);
    int dp[10001];
    fill(dp, dp + 10001, INT_MAX);
    dp[0] = 0, dp[1] = 1;
    vector<int> sqrs;
    for (int i = 1; i <= root; i++)
        sqrs.push_back(i * i);

    for (int i = 1; i <= n; i++)
        for (int j = sqrs.size() - 1; j >= 0; j--)
            if (i - sqrs[j] >= 0)
                dp[i] = min(dp[i], dp[i - sqrs[j]] + 1);
    return dp[n];
}

int numSquares2(int n) {
    int maxRoot = sqrt(n);
    int dp[10001];
    fill(dp, dp + 10001, INT_MAX);
    dp[0] = 0, dp[1] = 1;
    for (int i = 1; i <= maxRoot; i++) {
        int sqr_i = i * i;
        for (int j = sqr_i; j <= n; j++)
            dp[j] = min(dp[j], dp[j - sqr_i] + 1);
    }
    return dp[n];
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
