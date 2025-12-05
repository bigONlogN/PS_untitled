#include <iostream>
#include <stack>
using namespace std;

class Solution {
public:
    int max_area = 0;

    int find(vector<int>& root, int n) {
        if (root[n] < 0) return n; // 루트 노드의 루트 노드(부모)는 없으므로 음수로 설정(음수 절대값이 집합 크기)
        root[n] = find(root, root[n]); // 1(루트) <- 3 <- 7(리프) 이라면, find(7) == find(3) == find(1) == 1
        return root[n];
    }

    void union_f(vector<int>& root, int a, int b) {
        a = find(root, a);
        b = find(root, b);
        if (a == b) return; // 루트가 같으면 이미 같은 집합
        root[a] += root[b]; // 루트가 다르면 a의 루트에 다른 집합의 크기까지 포함하고,
        max_area = max(max_area, -root[a]);
        root[b] = a; // 한 집합으로 합쳐진 b의 루트는 a의 루트로 변경
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), any_one = 0;
        vector<int> root(m * n, -1);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (grid[i][j]) {
                    any_one++;
                    int cur_idx = (i * n) + j;
                    if (i > 0 && grid[i-1][j]) {
                        int up_idx = (i-1) * n + j;
                        union_f(root, up_idx, cur_idx);
                    }
                    if (j > 0 && grid[i][j-1]) {
                        int left_idx = (i * n) + j - 1;
                        union_f(root, left_idx, cur_idx);
                    }
                }
        return any_one == 0 ? any_one : max_area == 0 ? 1 : max_area;
    }
};

int main() {

    return 0;
}