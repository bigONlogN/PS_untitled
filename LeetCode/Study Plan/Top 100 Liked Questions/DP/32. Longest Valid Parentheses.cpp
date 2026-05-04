#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int longestValidParentheses(string s) {
        int n = s.length(), counter_open, result = 0;
        vector<int> dp(n+1, 0);

        for (int i = 2; i <= n; i++) {
            if (s[i-1] == '(') continue;
            if (s[i-2] == '(') dp[i] = dp[i-2] + 2;
            else { // 현재-직전 둘 다 닫는 괄호면,
                counter_open = i - dp[i - 1] - 1;
                if (counter_open > 0 && s[counter_open -1] == '(')
                    dp[i] = dp[counter_open - 1] + dp[i - 1] + 2;
            }
            result = max(result, dp[i]);
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}