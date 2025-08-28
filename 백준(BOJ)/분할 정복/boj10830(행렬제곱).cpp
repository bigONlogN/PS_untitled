#include <iostream>
#include <vector>
#define MOD 1000
using namespace std;
int N, product;
long long B;

vector<vector<int>> mul_matrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    vector<vector<int>> mul_mat(N, vector<int>(N));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            product = 0;
            for (int l = 0; l < N; l++) {
                product = (product + (A[i][l] * B[l][j] % MOD)) % MOD;
            }
            mul_mat[i][j] = product;
        }
    }

    return mul_mat;
}

vector<vector<int>> pow(const vector<vector<int>> &A, long long exp) {
    if (exp == 1) {
        vector<vector<int>> ret(N, vector<int>(N));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                ret[i][j] = (A[i][j] % MOD);
            }
        }
        return ret;
    }

    vector<vector<int>> newPow = pow(mul_matrix(A, A), exp / 2 );
    if (exp % 2 == 1) {
        newPow = (mul_matrix(newPow, A));
    }
    return newPow;
}

int main(int argc, const char * argv[]) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> B;
    vector<vector<int>> A(N, vector<int>(N));
    for (int i=0; i<N; i++) {
        for (int j=0; j<N; j++) {
            cin >> A[i][j];
        }
    }

    A = pow(A, B);
    for (int i=0; i<N; i++) {
        for (int j=0; j<N; j++) {
            cout << A[i][j] << " ";
        }
        cout << '\n';
    }
    return 0;
}
