#include <iostream>
#include <string>
using namespace std;

short m, n, longest;

short s_max(short a, short b) {
    return a > b ? a : b;
}

short backtrack(const vector<vector<int>>& matrix, vector<vector<short>>& dp, const int m_last, const int i, const int j) {
    if (i < 0 || m <= i || j < 0 || n <= j || m_last >= matrix[i][j]) return 0; // 조건 안되는 케이스 0부터 시작
    if (dp[i][j]) return dp[i][j];
    int m_cur = matrix[i][j];
    short a = backtrack(matrix, dp, m_cur, i+1, j);
    short b = backtrack(matrix, dp, m_cur, i, j+1);
    short c = backtrack(matrix, dp, m_cur, i-1, j);
    short d = backtrack(matrix, dp, m_cur, i, j-1);
    short p_longest = s_max(s_max(a + 1, b + 1), s_max(c + 1,d + 1)); // length에 1씩 더한(현재 좌표 길이 1) 것 중에 가장 큰 값으로 리턴
    dp[i][j] = p_longest;
    return p_longest;
}

int longestIncreasingPath(vector<vector<int>>& matrix) {
    m = matrix.size(), n = matrix[0].size(), longest = 1;
    vector<vector<short>> dp(m, vector<short>(n, 0));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            longest = max(longest,backtrack(matrix, dp, -1, i, j));
    return longest;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    vector<vector<int>> matrix = { {3, 4, 5}, {3, 2, 6}, {2, 2, 1} }; // { {9, 9, 4}, {6, 6, 8}, {2, 1, 1} };
    longestIncreasingPath(matrix);
    return 0;
}
