#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;

struct XY {
    int x, y;
};

int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};

void rot_bfs(vector<vector<int>>& grid, queue<XY>& q, int& elapse_time) {
    XY cur, neighbor;
    int time = 0, q_size;
    while (!q.empty()) {
        q_size = q.size();
        for (int i = 0; i < q_size; i++) {
            cur = q.front(); q.pop();
            elapse_time = max(elapse_time, time);
            for (int j = 0; j < 4; j++) {
                neighbor = {cur.x + dx[j], cur.y + dy[j]};
                if (neighbor.x < 0 || neighbor.x >= grid.size() || neighbor.y < 0 || neighbor.y >= grid[0].size()) continue;
                if (grid[neighbor.x][neighbor.y] == 1) {
                    q.push(neighbor);
                    grid[neighbor.x][neighbor.y] = 2;
                }
            }
        }
        time++;
    }
}

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        queue<XY> q;
        int result = 0, elapse_time = -1, gs = grid.size(), es = grid[0].size();

        for (int i = 0; i < gs; i++)
            for (int j = 0; j < es; j++)
                if (grid[i][j] == 2) q.push({i, j});

        rot_bfs(grid, q, elapse_time);

        for (int i = 0; i < gs; i++)
            for (int j = 0; j < es; j++) {
                if (grid[i][j] == 1) return -1;
                if (grid[i][j] == 2) result = elapse_time;
            }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
    vector<std::vector<int>> grid = {
        {2, 2},
        {1, 1},
        {0, 0},
        {2, 0}
    };
    s.orangesRotting(grid);
}