#include <iostream>
#include <algorithm>
#include <bitset>

using namespace std;

inline string longestPalindrome(string s) {
    int l = s.length(), startIdx = 0, maxLength = 1;
    bool dp[1000][1000];
    for (int i = 0; i < l; i++) dp[i][i] = true;
    for (int i = l-2; i >= 0; i--)
        for (int j = i + 1; j < l; j++) {
            dp[i][j] = false;
            if (s[i] == s[j]) {
                dp[i][j] = j - i < 3 ? true : dp[i+1][j-1];
                if (dp[i][j] && j - i + 1 > maxLength) {
                    maxLength = j - i + 1;
                    startIdx = i;
                }
            }
        }
    return s.substr(startIdx, maxLength);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    return 0;
}
