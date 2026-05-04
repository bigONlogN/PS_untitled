#include <iostream>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int minimumDeleteSum(string s1, string s2) {
        int n = s1.length(), m = s2.length();
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        // dp[0][j] -> s1 이 빈문자열일때를 0으로 구분하기 위해서, 첫 문자를 의미하는 s1[0] 은 dp[1][] 에 해당
        // s2[0:j] string을 s1이 0개인 빈문자열로 만드려면 j개 문자열을 모두 지우는데 필요한 ASCII 합
        // init
        for (int i = 1; i <= m; i++) dp[0][i] = dp[0][i-1] + s2[i-1];
        for (int i = 1; i <= n; i++) dp[i][0] = dp[i-1][0] + s1[i-1];

        // transfer
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                if (s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1]; // s1 i번째[i-1], s2 j번째[j-1] 문자가 같아서 지울게 없다. s1 i-1번째[i-2], s2 j-1번째[j-2] 일 때 ASCII 합과 같음
                else dp[i][j] = min(dp[i-1][j] + s1[i-1], dp[i][j-1] + s2[j-1]); // 문자가 다르면 두 문자열을 같게 만들 수 있는 최소값으로 지워야한다. dp[i-1][j]는 s1 i-1번째[i-2], s2 j번쨰[j-1] 문자가 같기위한 최소값을 지니고 있다. 여기에 s1 i번째[i-1] 를 지우는 ASCII를 추가하면 s1, s2가 같아지는 최소 ASCII 가 된다.
        return dp[n][m];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
