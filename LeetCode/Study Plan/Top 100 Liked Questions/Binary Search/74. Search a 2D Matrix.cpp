#include <iostream>
using namespace std;

class Solution {
public:
    inline int binRow(vector<vector<int>>& matrix, int target, int m, int n) {
        int s = 0, e = m - 1, h;
        while (s < e) {
            h = (s + e) / 2;
            if (matrix[h][0] > target) { e = h - 1; continue; }
            if (matrix[h][0] <= target) {
                if (matrix[h][n - 1] >= target) return h;
                else s = h + 1;
            }
        }
        return (s + e) / 2;
    }

    inline bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size(), row;
        row = binRow(matrix, target, m, n);
        for (int j = 0; j < n; j++)
            if (matrix[row][j] == target) return true;
        return false;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}