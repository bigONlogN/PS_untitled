#include <iostream>
#include <vector>
#define MOD 1000000007
#define ROW 2
#define COL 2
#define COMM 2

using namespace std;
long long N, product;

vector<vector<long long>> mul_matrix(const vector<vector<long long>> &A, const vector<vector<long long>> &B) {
    vector<vector<long long>> mul_mat(ROW, vector<long long>(COL));

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            product = 0;
            for (int l = 0; l < COMM; l++) {
                product = (product + (A[i][l] * B[l][j] % MOD)) % MOD;
            }
            mul_mat[i][j] = product;
        }
    }

    return mul_mat;
}

vector<vector<long long>> pow(const vector<vector<long long>> &A, long long exp) {
    if (exp == 1) {
        vector<vector<long long>> ret(ROW, vector<long long>(COL));
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                ret[i][j] = (A[i][j] % MOD);
            }
        }
        return ret;
    }

    vector<vector<long long>> newPow = pow(mul_matrix(A, A), exp / 2 );
    if (exp % 2 == 1) {
        newPow = (mul_matrix(newPow, A));
    }
    return newPow;
}

int main(int argc, const char * argv[]) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    vector<vector<long long>> A(ROW, vector<long long>(COL, 1));
    A[1][1] = 0;

    if (N == 1) {
        cout << 1;
        return 0;
    }
    A = pow(A, N-1);
    cout << A[0][0];
    return 0;
}
