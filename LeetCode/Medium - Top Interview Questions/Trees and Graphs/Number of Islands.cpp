#include <iostream>
#include <queue>
using namespace std;

int dx[4] = { 0, 0, 1, -1 };
int dy[4] = { 1, -1, 0, 0 };
int row, col;
pair<int, int> p;

void dfs(vector<vector<char>>& grid, vector<vector<bool>>& visited, int x, int y) {
    visited[x][y] = true;
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (nx < 0 || nx >= row || ny < 0 || ny >= col) continue;
        if (grid[nx][ny] == '1' && !visited[nx][ny]) dfs(grid, visited, nx, ny);
    }
}

void bfs(vector<vector<char>>& grid, vector<vector<bool>>& visited, int x, int y) {
    queue<pair<int, int>> q;
    q.push(make_pair(x, y));
    visited[x][y] = true;
    while (!q.empty()) {
        p = q.front();
        x = p.first;
        y = p.second;
        q.pop();
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx < 0 || nx >= row || ny < 0 || ny >= col) continue;
            if (grid[nx][ny] == '1' && !visited[nx][ny]) {
                visited[nx][ny] = true;
                q.push(make_pair(nx, ny));
            }
        }
    }
}

int numIslands(vector<vector<char>>& grid) {
    int result = 0;
    row = grid.size();
    col = grid[0].size();
    vector<vector<bool>> visited(row, vector<bool>(col, false));

    for (int i = 0; i < row; i++)
        for (int j = 0; j < col; j++)
            if (grid[i][j] == '1' && !visited[i][j]) { result++; bfs(grid, visited, i, j); }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
