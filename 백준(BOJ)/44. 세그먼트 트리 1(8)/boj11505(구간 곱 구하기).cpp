#include <iostream>
#include <cmath>
// #define LEAF_START_IDX (1 << 20) // 2^20
#define MAX_ITEMS (1 << 21) // 2^21
#define MOD 1000000007
using namespace std;

// 세그먼트 트리 1차원 배열 구현
// [2^0, 2^1 -1], [2^1, 2^2 -1], [2^2, 2^3 -1], ... [2^n, 2^(n+1) -1]
// [1], [2, 3], [4, 5, 6, 7], ..... [2^20, 2^21 -1]
// 부모 인덱스: i, left child 인덱스: 2*i, right child 인덱스: 2*i +1
// (left child 인덱스) / 2 = 부모 인덱스, (right child 인덱스) / 2 = 부모 인덱스

// 주어진 leaf 노드 숫자가 n개라면 n보다 크거나 같은 최소 2의 지수값만큼(n=1,000,000 이면, 2^20 = 1048576)에 할당되고,
// leaf와 root 를 포함한 세그먼트 트리 모든 노드의 개수는 leaf 노드 2의 지수값의 2배(즉 모든 노드 개수 2^21 = 2,097,152개)
// r_bound 는 리프노드 전체 구간의 마지막 인덱스이기 때문에 N-1 이 아니라 leaf_start_idx - 1

int N, M, K, a, b, leaf_start_idx;
long long c, seg_t[MAX_ITEMS];

void s_construct() { // 리프 노드들 직전 마지막 노드부터 1번 인덱스 노드까지 (left/right child 로)생성
    for (int i = leaf_start_idx -1; i > 0; i--)
        seg_t[i] = ((seg_t[i*2] % MOD) * (seg_t[i*2 +1] % MOD)) % MOD;
}

void update(int leaf_idx, long long new_v) {
    int i = leaf_start_idx + leaf_idx;
    seg_t[i] = new_v;

    while (i > 1) {
        i /= 2;
        seg_t[i] = ((seg_t[i*2] % MOD) * (seg_t[i*2 +1] % MOD)) % MOD;
    }
}

// now만 depth 가 반영된 인덱스이고, 나머지 모든 인덱스는 리프노드 depth의 인덱스
long long mul_op(int si, int ei, int now, int l_bound, int r_bound) {
    if (ei < l_bound || si > r_bound) return 1;
    if (si <= l_bound && r_bound <= ei) return seg_t[now];
    int mid = (l_bound + r_bound) / 2;
    return (mul_op(si, ei, now * 2, l_bound, mid)%MOD) * (mul_op(si, ei, now * 2 + 1, mid + 1, r_bound)%MOD) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr); cout.tie(nullptr);
    cin >> N >> M >> K;
    int pow = ceil(log2(N));
    leaf_start_idx = (1 << pow);
    // memset(seg_t, 1, sizeof(long long)*(leaf_start_idx * 2));
    fill(seg_t, seg_t + (2 * leaf_start_idx), 1);
    for (int i = leaf_start_idx; i < leaf_start_idx + N; i++) cin >> seg_t[i]; // 리프 노드 입력
    s_construct();
    for (int i = 0; i < M + K; i++) {
        cin >> a >> b >> c;
        if (a == 1) update(b - 1, c);
        else cout << (mul_op(b - 1, c - 1, 1, 0, leaf_start_idx - 1) % MOD) << '\n';
    }
    return 0;
}
