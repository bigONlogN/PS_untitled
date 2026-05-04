#include <algorithm>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

class Solution {
public:
    inline int find(vector<int>& root, int n) {
        if (root[n] < 0) return n; // 루트 노드의 루트 노드(부모)는 없으므로 음수로 설정(음수 절대값이 집합 크기)
        root[n] = find(root, root[n]); // 1(루트) <- 3 <- 7(리프) 이라면, find(7) == find(3) == find(1) == 1
        return root[n];
    }

    inline void union_f(vector<int>& root, int a, int b) {
        a = find(root, a);
        b = find(root, b);
        if (a == b) return; // 루트가 같으면 이미 같은 집합
        root[a] += root[b]; // 루트가 다르면 a의 루트에 다른 집합의 크기까지 포함하고,
        root[b] = a; // 한 집합으로 합쳐진 b의 루트는 a의 루트로 변경
    }

    inline bool isConnected(const vector<vector<int>>& grid, int t) {
        int n = grid.size(), colcur, colbf, rowcur, rowbf, cur, left, up;
        vector<int>root(n * n, -1);
        for (int i = 1; i < n; i++) {
            colcur = grid[i][0];
            colbf = grid[i-1][0];
            rowcur = grid[0][i];
            rowbf = grid[0][i-1];
            if (colcur <= t && colbf <= t) union_f(root, colcur, colbf);
            if (rowcur <= t && rowbf <= t) union_f(root, rowcur, rowbf);
        }
        for (int i = 1; i < n; i++)
            for (int j = 1; j < n; j++) {
                cur = grid[i][j];
                left = grid[i][j-1];
                up = grid[i-1][j];
                if (cur > t) continue;
                if (up <= t) union_f(root, cur, up);
                if (left <= t) union_f(root, cur, left);
            }
        return find(root, grid[0][0]) == find(root, grid[n-1][n-1]);
    }

    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size(), l = max(grid[0][0], grid[n-1][n-1]), r = n * n - 1, m, result;
        while (l < r) {
            m = (l + r) / 2;
            if (isConnected(grid, m)) {
                result = m;
                r = m - 1;
            } else l = m + 1;
        }
        m = (l + r) / 2;
        if (isConnected(grid, m)) result = m;
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}