#include <vector>
using namespace std;

class Solution {
public:
    short dx[4] = { 0, 1, 0, -1 };
    short dy[4] = { 1, 0, -1, 0 };

    void dfs(const vector<vector<int>>& matrix, bool visited[][10], vector<int>& result, int i, int j, int dir) {
        if (i < 0 || i >= matrix.size() || j < 0 || j >= matrix[0].size() || visited[i][j]) return;
        visited[i][j] = true;
        result.push_back(matrix[i][j]);
        int ni = i + dx[dir];
        int nj = j + dy[dir];
        if (ni < 0 || ni >= matrix.size() || nj < 0 || nj >= matrix[0].size() || visited[ni][nj]) {
            dir = (dir + 1) % 4;
            ni = i + dx[dir];
            nj = j + dy[dir];
        }
        dfs(matrix, visited, result, ni, nj, dir);
    }

    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> result;
        result.clear();
        bool visited[10][10];
        for (int i = 0; i < matrix.size(); i++)
            for (int j = 0; j < matrix[0].size(); j++)
                visited[i][j] = false;
        dfs(matrix, visited, result, 0, 0, 0);
        return result;
    }
};