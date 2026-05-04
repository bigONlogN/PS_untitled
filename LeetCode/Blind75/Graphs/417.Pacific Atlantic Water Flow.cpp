#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Solution {
public:
    int m, n, dx[4] = { 1, 0, -1, 0 }, dy[4] = { 0, 1, 0, -1 }, ni, nj;

    void backtrack(const vector<vector<int>>& heights, vector<vector<bool>>& visited, vector<vector<int>>& dp, int i, int j, bool& pcf, bool& atl) {
        if (pcf && atl) return;
        if (dp[i][j] > -1) {
            if (dp[i][j] & 1) pcf = true;
            if (dp[i][j] & 2) atl = true;
            return;
        }
        if (i == 0 || j == 0) pcf = true;
        if (i == m-1 || j == n-1) atl = true;
        if (pcf && atl) return;
        visited[i][j] = true;

        for (int d = 0; d < 4; d++) {
            ni = i + dx[d];
            nj = j + dy[d];
            if (ni < 0 || ni >= m || nj < 0 || nj >= n || visited[ni][nj] || heights[i][j] < heights[ni][nj]) continue;
            backtrack(heights, visited, dp, ni, nj, pcf, atl);
        }
        visited[i][j] = false;
    }

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        vector<vector<int>> result;
        bool pcf, atl;
        m = heights.size(), n = heights[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        vector<vector<int>> dp(m, vector<int>(n, -1)); // -1: 탐색 필요, 0: 모두 연결X, 1: pcf만, 2: atl만, 3: 모두 연결O
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                pcf = false; atl = false;
                backtrack(heights, visited, dp, i, j, pcf, atl);
                if (pcf && atl) {
                    result.push_back({i, j});
                    dp[i][j] = 3;
                } else if (pcf) dp[i][j] = 1;
                else if (atl) dp[i][j] = 2;
                else dp[i][j] = 0;
            }
        return result;
    }
};