#include <iostream>
#include <string>
#include <vector>
using namespace std;
int dx[4] = { 0, 0, 1, -1 };
int dy[4] = { 1, -1, 0, 0 };
int n, m;
void bfs() {}

void dfs(const vector<vector<char>>& board, const string& word, vector<vector<bool>>& visited, int depth, int x, int y, bool& result) {
    visited[x][y] = true;
    if (depth == word.size() -1) { result = true; return; }
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (0 > nx || nx >= n || 0 > ny || ny >= m) continue;
        if (!visited[nx][ny] && board[nx][ny] == word[depth + 1]) {
            dfs(board, word, visited, depth + 1, nx, ny, result);
            // visited[x][y] = false; ???
        }
    }
    visited[x][y] = false;
}

bool exist(vector<vector<char>>& board, string word) {
    n = board.size();
    m = board[0].size();
    bool result = false;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (board[i][j] == word[0]) {
                vector<vector<bool>> visited(n, vector<bool>(m, false));
                dfs(board, word, visited, 0, i, j, result);
                if (result) return true;
            }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
