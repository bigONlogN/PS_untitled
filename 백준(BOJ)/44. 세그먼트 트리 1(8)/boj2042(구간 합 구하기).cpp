#include <iostream>
#include <cmath>
// #define LEAF_START_IDX (1 << 20) // 2^20
#define MAX_ITEMS (1 << 21) // 2^21
using namespace std;

// 세그먼트 트리 1차원 배열 구현
// [2^0, 2^1 -1], [2^1, 2^2 -1], [2^2, 2^3 -1], ... [2^n, 2^(n+1) -1]
// [1], [2, 3], [4, 5, 6, 7], ..... [2^20, 2^21 -1]
// 부모 인덱스: i, left child 인덱스: 2*i, right child 인덱스: 2*i +1
// (left child 인덱스) / 2 = 부모 인덱스, (right child 인덱스) / 2 = 부모 인덱스

// 주어진 leaf 노드 숫자가 n개라면 n보다 크거나 같은 최소 2의 지수값만큼(n=1,000,000 이면, 2^20 = 1048576)에 할당되고,
// leaf와 root 를 포함한 세그먼트 트리 모든 노드의 개수는 leaf 노드 2의 지수값의 2배(즉 모든 노드 개수 2^21 = 2,097,152개)

int N, M, K, a, b, leaf_start_idx;
long long c, seg_t[MAX_ITEMS];

void s_construct() { // 리프 노드들 직전 마지막 노드부터 1번 인덱스 노드까지 (left/right child 로)생성
    for (int i = leaf_start_idx -1; i > 0; i--)
        seg_t[i] = seg_t[i*2] + seg_t[i*2 +1];
}

void update(int leaf_idx, long long new_v) {
    int i = leaf_start_idx + leaf_idx;
    seg_t[i] = new_v;

    while (i > 1) {
        i /= 2;
        seg_t[i] = seg_t[i*2] + seg_t[i*2 +1];
    }
}

// now만 depth 가 반영된 인덱스이고, 나머지 모든 인덱스는 리프노드 depth의 인덱스
long long sum_op(int leaf_si, int leaf_ei, int now, int now_leaf_l, int now_leaf_r) {
    if (leaf_ei < now_leaf_l || leaf_si > now_leaf_r) return 0;
    if (leaf_si <= now_leaf_l && now_leaf_r <= leaf_ei) return seg_t[now];
    int mid = (now_leaf_l + now_leaf_r) / 2;
    return sum_op(leaf_si, leaf_ei, now * 2, now_leaf_l, mid) + sum_op(leaf_si, leaf_ei, now * 2 + 1, mid + 1, now_leaf_r);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr); cout.tie(nullptr);
    cin >> N >> M >> K;
    int pow = ceil(log2(N));
    leaf_start_idx = (1 << pow);
    for (int i = leaf_start_idx; i < leaf_start_idx + N; i++) cin >> seg_t[i]; // 리프 노드 입력
    s_construct();
    for (int i = 0; i < M + K; i++) {
        cin >> a >> b >> c;
        if (a == 1) update(b - 1, c);
        else cout << sum_op(b - 1, c - 1, 1, 0, leaf_start_idx - 1) << '\n';
    }
    return 0;
}
