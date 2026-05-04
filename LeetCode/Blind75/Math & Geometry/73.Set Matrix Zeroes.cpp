#include <vector>
#include <unordered_set>
using namespace std;

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        unordered_set<int> row, col;
        int m = matrix.size(), n = matrix[0].size();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (!matrix[i][j]) {
                    row.insert(i);
                    col.insert(j);
                }
        for (const int& r: row)
            for (int j = 0; j < n; j++)
                matrix[r][j] = 0;

        for (const int& c: col)
            for (int i = 0; i < m; i++)
                matrix[i][c] = 0;
    }
};