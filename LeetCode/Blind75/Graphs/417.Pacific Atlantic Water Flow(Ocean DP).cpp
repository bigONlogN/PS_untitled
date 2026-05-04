#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Solution {
public:
    int m, n, dx[4] = { 1, 0, -1, 0 }, dy[4] = { 0, 1, 0, -1 }, ni, nj;
    inline void backtrack(const vector<vector<int>>& heights, vector<vector<bool>>& dp, int i, int j) {
        dp[i][j] = true;
        for (int d = 0; d < 4; d++) {
            ni = i + dx[d];
            nj = j + dy[d];
            if (ni < 0 || ni >= m || nj < 0 || nj >= n || dp[ni][nj] || heights[i][j] > heights[ni][nj]) continue;
            backtrack(heights, dp, ni, nj);
        }
    }

    inline vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        vector<vector<int>> result;
        m = heights.size(), n = heights[0].size();
        vector<vector<bool>> pacific_dp(m, vector<bool>(n, false));
        vector<vector<bool>> atlantic_dp(m, vector<bool>(n, false));
        for (int i = 0; i < m; i++) backtrack(heights, pacific_dp, i, 0);
        for (int j = 1; j < n; j++) backtrack(heights, pacific_dp, 0, j);
        for (int i = 0; i < m; i++) backtrack(heights, atlantic_dp, i, n-1);
        for (int j = 0; j < n-1; j++) backtrack(heights, atlantic_dp, m-1, j);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (pacific_dp[i][j] && atlantic_dp[i][j]) result.push_back({i, j});
        return result;
    }
};