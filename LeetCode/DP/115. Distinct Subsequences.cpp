#include <iostream>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int numDistinct(string s, string t) {
        int sl = s.length(), tl = t.length();
        vector<vector<unsigned int>> dp(sl + 1, vector<unsigned int>(tl + 1, 0));
        for (int i = 0; i <= sl; i++) dp[i][0] = 1;

        for (int i = 1; i <= sl; i++)
            for (int j = 1; j <= tl; j++) {
                dp[i][j] = dp[i - 1][j]; // 문자가 다르면 사용할 수 없으니 skip 만 가능
                if (s[i-1] == t[j-1]) dp[i][j] += dp[i - 1][j - 1]; // 문자가 같으면 skip 과 선택 모두 가능하므로 dp[i][j] 에 dp[i - 1][j], dp[i - 1][j - 1] 모두 포함
            }
        return dp[sl][tl];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
