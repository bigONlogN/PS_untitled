#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int numTrees(int n) {
        vector<int> dp(n+3, 0);
        dp[0] = 1, dp[1] = 1, dp[2] = 2, dp[3] = 5;
        for (int i = 4; i <= n; i++) // BST 원소 수
            for (int j = 0; j < i; j++) // 루트의 인덱스에 따른 left subtree 개수, i-j-1: right subtree 개수
                dp[i] += dp[j] * dp[i-j-1];
        return dp[n];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
