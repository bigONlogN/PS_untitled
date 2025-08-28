class Solution {
public:

    int numDecodings(string s) {
        if (s[0] == '0') return 0;
        int dp[101] = { 1, 0, }, size = s.size();
        for (int i = 1; i < size; ++i) {
            if (s[i] != '0') dp[i] += dp[i - 1];
            int twoDigit = stoi(s.substr(i-1, 2));
            if (10 <= twoDigit && twoDigit <= 26) {
                if (i > 1) dp[i] += dp[i - 2];
                if (i == 1) dp[i]++;
            }
        }
        return dp[size - 1];
    }

};