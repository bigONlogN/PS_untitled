#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    inline int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size(), mn = max(m,n), result = 0;
        // dp -> 1~m, 1~n, matrix -> 0~m-1, 0~n-1
        // dp[i][j] means largest square side length from right below(matrix[i-1][j-1])
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= mn; i++) {
            if (i <= n) {
                dp[1][i] = matrix[0][i-1] - '0';
                if (!result && dp[1][i]) result = 1;
            }
            if (i <= m) {
                dp[i][1] = matrix[i-1][0] - '0';
                if (!result && dp[i][1]) result = 1;
            }
        }
        for (int i = 2; i <= m; i++)
            for (int j = 2; j <= n; j++)
                if (matrix[i-1][j-1] - '0') {
                    dp[i][j] = min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]}) + 1;
                    result = max(result, dp[i][j]);
                }
        return result * result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
