#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <bitset>

using namespace std;

void transpose(vector<vector<int>>& matrix, int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = i; j < c; j++)
            swap(matrix[i][j], matrix[j][i]);
}

void rowSwap(vector<vector<int>>& matrix, int r, int c) {
    for (int j = 0; j < c; j++)
        for (int i = 0; i < r / 2; i++)
            swap(matrix[i][j], matrix[r-1 -i][j]);
}

void rotate(vector<vector<int>>& matrix) {
    int r = matrix.size(), c = matrix[0].size();
    rowSwap(matrix, r, c);
    transpose(matrix, r, c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
