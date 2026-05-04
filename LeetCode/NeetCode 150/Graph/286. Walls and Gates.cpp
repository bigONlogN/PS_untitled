#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

class Solution {
public:
    struct XY {
        int x, y;
    };

    int dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
    queue<XY> q;

    inline void bfs(vector<vector<int>>& rooms, const int n, const int m, int rank) {
        int qsize, nx, ny;
        XY cur;
        while (!q.empty()) {
            qsize = q.size();
            for (int i = 0; i < qsize; i++) {
                cur = q.front(); q.pop();
                for (int j = 0; j < 4; j++) {
                    nx = cur.x + dx[j];
                    ny = cur.y + dy[j];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= m || rooms[nx][ny] != INT_MAX) continue;
                    rooms[nx][ny] = rank;
                    q.push({nx, ny});
                }
            }
            rank++;
        }
    }

    void wallsAndGates(vector<vector<int>>& rooms) {
        int n = rooms.size(), m = rooms[0].size();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (rooms[i][j] == 0) q.push({i, j});
        bfs(rooms, n, m, 1);
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}