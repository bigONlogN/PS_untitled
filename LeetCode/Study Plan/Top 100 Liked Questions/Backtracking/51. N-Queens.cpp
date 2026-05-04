#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    vector<vector<string>> result;
    vector<string> chess;
    vector<bool> Qcol, Qrd, Qld;

    void backtrack(int row) {
        int n = chess.size();
        if (row == n) {
            result.push_back(chess);
            return;
        }
        for (int c = 0; c < n; c++) {
            if (Qcol[c] || Qrd[n - row + c] || Qld[row + c]) continue;
            chess[row][c] = 'Q';
            Qcol[c] = true;
            Qrd[n - row + c] = true;
            Qld[row + c] = true;
            backtrack(row + 1);
            Qcol[c] = false;
            Qrd[n - row + c] = false;
            Qld[row + c] = false;
            chess[row][c] = '.';
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        chess.assign(n, string(n, '.'));
        Qcol.assign(n, false);
        Qrd.assign(2 * n, false);
        Qld.assign(2 * n, false);
        backtrack(0);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
}