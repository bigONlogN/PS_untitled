#include <iostream>
using namespace std;

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        short dp[1001][1001], t1_s = text1.size(), t2_s = text2.size();
        for (int i = 1; i <= t1_s; i++)
            for (int j = 1; j <= t2_s; j++)
                dp[i][j] = text1[i-1] == text2[j-1] ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
        return dp[t1_s][t2_s];
    }
};