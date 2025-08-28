#include <iostream>
#include <vector>
using namespace std;

int N, M, K, product;

void mul_matrix(const vector<vector<int>> &A, const vector<vector<int>> &B) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K; j++) {
            product = 0;
            // A의 행(N개 원소) * B의 열(N개 원소) 출력
            for (int l = 0; l < M; l++) {
                // 곱의 합
                product += A[i][l] * B[l][j];
            }
            // 출력
            cout << product << ' ';
        }
        cout << '\n';
    }
}

int main(int argc, const char * argv[]) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    vector<vector<int>> A(N, vector<int>(M));
    for (int i=0; i<N; i++) {
        for (int j=0; j<M; j++) {
            cin >> A[i][j];
        }
    }

    cin >> M >> K;
    vector<vector<int>> B(M, vector<int>(K));
    for (int i=0; i < M; i++) {
        for (int j=0; j < K; j++) {
            cin >> B[i][j];
        }
    }

    mul_matrix(A, B);
    return 0;
}
