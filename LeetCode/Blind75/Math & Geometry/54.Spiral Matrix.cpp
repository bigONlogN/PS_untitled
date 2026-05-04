#include <vector>
using namespace std;

class Solution {
public:
    short dx[4] = { 0, 1, 0, -1 };
    short dy[4] = { 1, 0, -1, 0 };

    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> result;
        bool visited[10][10];
        short dir = 0, m = matrix.size(), n = matrix[0].size(), i = 0, j = 0, ni, nj; // dir % 4 = 0, 1, 2, 3, 0, 1, 2, 3 ...
        while (true) {
            visited[i][j] = true;
            result.push_back(matrix[i][j]);
            ni = i + dx[dir];
            nj = j + dy[dir];
            if (ni < 0 || ni >= m || nj < 0 || nj >= n || visited[ni][nj]) {
                dir = (dir + 1) % 4;
                ni = i + dx[dir];
                nj = j + dy[dir];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n || visited[ni][nj]) return result;
            }
            i = ni;
            j = nj;
        }
        return result;
    }
};