#include <iostream>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int w1len = word1.length(), w2len = word2.length(), len = max(w1len, w2len);
        vector<vector<int>> dp(w1len + 1, vector<int>(w2len + 1, 0));
        for (int i = 1; i <= len; i++) {
            if (i <= w1len) dp[i][0] = i;
            if (i <= w2len) dp[0][i] = i;
        }
        for (int i = 1; i <= w1len; i++)
            for (int j = 1; j <= w2len; j++)
                if (word1[i-1] == word2[j-1]) dp[i][j] = dp[i-1][j-1];
                else dp[i][j] = min({ dp[i-1][j], dp[i][j-1], dp[i-1][j-1] }) + 1;
        return dp[w1len][w2len];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}