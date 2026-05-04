#include <iostream>
#include <vector>
#include <cmath>
#define MAX_IDX 20000
#define N_TO_IDX 10000

using namespace std;

int LEAF_START, pow2;

void update(vector<int>& seg_t, int leaf_idx) {
    int i = LEAF_START + leaf_idx; // 리프 인덱스[0, 20000]을 세그먼트 트리 인덱스[2^15, 2^15+20000]로 변경
    seg_t[i]++;
    while (i > 1) {
        i /= 2;
        seg_t[i] = seg_t[i*2] + seg_t[i*2 +1];
    }
}

// seg_now만 depth 가 반영된 세그먼트트리 인덱스[1, 2^15+20000]이고, 나머지 모든 인덱스는 리프노드 depth의 인덱스[0, 20000]
int sum_op(const vector<int>& seg_t, const int leaf_si, const int leaf_ei, int seg_now, int now_leaf_l, int now_leaf_r) {
    if (leaf_ei < now_leaf_l || leaf_si > now_leaf_r) return 0; // 아웃바운드 케이스(구간합이므로 덧셈 연산이 변하지 않는 항등원 리턴)
    if (leaf_si <= now_leaf_l && now_leaf_r <= leaf_ei) return seg_t[seg_now]; // 인바운드 케이스
    int mid = (now_leaf_l + now_leaf_r) / 2;
    return sum_op(seg_t, leaf_si, leaf_ei, seg_now * 2, now_leaf_l, mid)
        + sum_op(seg_t, leaf_si, leaf_ei, seg_now * 2 + 1, mid + 1, now_leaf_r);
}

vector<int> countSmaller(vector<int>& nums) {
    int size = nums.size(), leaf_idx;
    pow2 = ceil(log2(MAX_IDX)); // ceil(14.28) = 15
    LEAF_START = (1 << pow2); // 2^15 = 32768
    vector<int> seg_t(LEAF_START << 1, 0), result; // 세그먼트트리 마지막 인덱스는 2^16 -1 여야 하므로 벡터 사이즈 2^16
    result.reserve(size);
    for (int i = size - 1; i >= 0; i--) {
        leaf_idx = nums[i] + N_TO_IDX; // 리프 첫 원소 인덱스 0 기준, 0 <= <= 20000
        update(seg_t, leaf_idx);
        result.push_back(sum_op(seg_t, 0, leaf_idx - 1, 1, 0, LEAF_START - 1));
    }
    return vector<int>(result.rbegin(), result.rend());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
