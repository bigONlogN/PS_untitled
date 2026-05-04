#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

struct Node {
    short x, y;
};
short dx[4] = { 1, 0, -1, 0 }, dy[4] = { 0, 1, 0, -1 }, m, n;

inline void dfs(vector<vector<char>>& board, vector<vector<bool>>& visited, short x, short y, bool turnX) {
    visited[x][y] = true;
    if (turnX) board[x][y] = 'X';

    for (int i = 0; i < 4; i++) {
        short nx = x + dx[i];
        short ny = y + dy[i];
        if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
        if (board[nx][ny] == 'O' && !visited[nx][ny])
            dfs(board, visited, nx, ny, turnX);
    }
}

inline void bfs(vector<vector<char>>& board, vector<vector<bool>>& visited, short x, short y, const bool turnX) {
    queue<Node> q;
    Node node = {x, y};
    q.push(node);
    visited[x][y] = true;
    while (!q.empty()) {
        node = q.front(); q.pop();
        x = node.x; y = node.y;
        if (turnX) board[x][y] = 'X';
        for (int i = 0; i < 4; i++) {
            short nx = x + dx[i];
            short ny = y + dy[i];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (board[nx][ny] == 'O' && !visited[nx][ny]) {
                q.push({nx, ny});
                visited[nx][ny] = true;
            }
        }
    }
}

inline void solve(vector<vector<char>>& board) {
    m = board.size();
    n = board[0].size();
    if (m < 3 || n < 3) return;
    vector<vector<bool>> visited(m, vector<bool>(n, false));
    for (int i = 0; i < m; i++) {
        if (board[i][0] == 'O' && !visited[i][0])
            bfs(board, visited, i, 0, false);
        if (board[i][n-1] == 'O' && !visited[i][n-1])
            bfs(board, visited, i, n-1, false);
    }
    for (int j = 1; j < n-1; j++) {
        if (board[0][j] == 'O' && !visited[0][j])
            bfs(board, visited, 0, j, false);
        if (board[m-1][j] == 'O' && !visited[m-1][j])
            bfs(board, visited, m-1, j, false);
    }
    for (int i = 1; i < m-1; i++)
        for (int j = 1; j < n-1; j++)
            if (board[i][j] == 'O' && !visited[i][j])
                bfs(board, visited, i, j, true);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
