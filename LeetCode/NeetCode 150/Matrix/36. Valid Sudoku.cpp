#include <algorithm>
#include <vector>
#include <bitset>

using namespace std;

class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        char in;
        int n = board.size(), cur, sub_i;
        bitset<11> row[9], col[9], sub[9];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                in = board[i][j];
                if (in == '.') continue;
                cur = in - '0';
                sub_i = ((i / 3) * 3) + (j / 3);
                if (row[i][cur] || col[j][cur] || sub[sub_i][cur]) return false;
                row[i].set(cur);
                col[j].set(cur);
                sub[sub_i].set(cur);
            }
        return true;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}