#include <iostream>
#include <cmath>
#include <algorithm>
// #define LEAF_START_IDX (1 << 17) // 2^17
#define MAX_ITEMS (1 << 18) // 2^18 = 2^(ceil(log2(100000))) * 2
#define MAX_INIT 1000000000
using namespace std;

// 세그먼트 트리 1차원 배열 구현
// [2^0, 2^1 -1], [2^1, 2^2 -1], [2^2, 2^3 -1], ... [2^n, 2^(n+1) -1]
// [1], [2, 3], [4, 5, 6, 7], ..... [2^20, 2^21 -1]
// 부모 인덱스: i, left child 인덱스: 2*i, right child 인덱스: 2*i +1
// (left child 인덱스) / 2 = 부모 인덱스, (right child 인덱스) / 2 = 부모 인덱스

// 주어진 leaf 노드 숫자가 n개라면 n보다 크거나 같은 최소 2의 지수값만큼(n=1,000,000 이면, 2^20 = 1048576)에 할당되고,
// leaf와 root 를 포함한 세그먼트 트리 모든 노드의 개수는 leaf 노드 2의 지수값의 2배(즉 모든 노드 개수 2^21 = 2,097,152개)
// r_bound 는 리프노드 전체 구간의 마지막 인덱스이기 때문에 N-1 이 아니라 leaf_start_idx - 1

int N, M, a, b, leaf_start_idx;
int seg_max[MAX_ITEMS], seg_min[MAX_ITEMS]; // max는 1로 초기화, min은 10억으로 초기화

inline int fast_input() {
    int x = 0, c = getchar_unlocked(), neg = 0;
    while ((c < '0' || c > '9') && c != '-') c = getchar_unlocked();
    if (c == '-') neg = 1, c = getchar_unlocked();
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return neg ? -x : x;
}

void s_construct(int seg_t[], bool isMax) { // 리프 노드들 직전 마지막 노드부터 1번 인덱스 노드까지 (left/right child 로)생성
    for (int i = leaf_start_idx -1; i > 0; i--)
        if (isMax) seg_t[i] = max(seg_t[i*2], seg_t[i*2 +1]);
        else seg_t[i] = min(seg_t[i*2], seg_t[i*2 +1]);
}

int read_op(const int seg_t[], bool isMax, int si, int ei, int now, int l_bound, int r_bound) {
    if (ei < l_bound || si > r_bound)
        if (isMax) return 1;
        else return MAX_INIT;

    if (si <= l_bound && r_bound <= ei) return seg_t[now];
    int mid = (l_bound + r_bound) / 2;

    if (isMax) return max(read_op(seg_t, isMax, si, ei, now * 2, l_bound, mid), read_op(seg_t, isMax, si, ei, now * 2 + 1, mid + 1, r_bound));
    else return min(read_op(seg_t, isMax, si, ei, now * 2, l_bound, mid), read_op(seg_t, isMax, si, ei, now * 2 + 1, mid + 1, r_bound));
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    N = fast_input(); M = fast_input();
    int pow = ceil(log2(N));
    leaf_start_idx = (1 << pow);
    fill(seg_max, seg_max + (2 * leaf_start_idx), 1);
    fill(seg_min, seg_min + (2 * leaf_start_idx), MAX_INIT);
    for (int i = leaf_start_idx; i < leaf_start_idx + N; i++) { // 리프 노드 입력
        a = fast_input();
        seg_max[i] = a;
        seg_min[i] = a;
    }
    s_construct(seg_max, true);
    s_construct(seg_min, false);
    for (int i = 0; i < M; i++) {
        a = fast_input();
        b = fast_input();
        cout << read_op(seg_min, false, a - 1, b - 1, 1, 0, leaf_start_idx - 1) << ' ';
        cout << read_op(seg_max, true, a - 1, b - 1, 1, 0, leaf_start_idx - 1) << '\n';
    }
    return 0;
}
