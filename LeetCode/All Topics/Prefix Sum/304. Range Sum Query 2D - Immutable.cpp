#include <iostream>
#include <stack>
using namespace std;

class NumMatrix {
public:
    int m, n;
    vector<vector<int>> sum;

    inline NumMatrix(vector<vector<int>>& matrix) {
        m = matrix.size(), n = matrix[0].size();
        sum.assign(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                sum[i + 1][j + 1] = sum[i + 1][j] + sum[i][j + 1] - sum[i][j] + matrix[i][j];
    }

    inline int sumRegion(int row1, int col1, int row2, int col2) {
        return sum[row2+1][col2+1] - sum[row2+1][col1] - sum[row1][col2+1] + sum[row1][col1];
    }
};

int main() {
    vector<vector<int>> matrix = { {3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5} };
    NumMatrix nm(matrix);
    for (int i = 0; i < matrix.size() + 1; i++) {
        for (int j = 0; j < matrix[0].size() + 1; j++)
            cout << nm.sum[i][j] << " ";
        cout << '\n';
    }
    cout << "sum: " << nm.sumRegion(2,1,4,3) << '\n';
    cout << "sum: " << nm.sumRegion(1,1,2,2) << '\n';
    return 0;
}