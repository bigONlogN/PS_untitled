#include <iostream>
#include <string>
#include <algorithm>
#define MAX_N 1000000
#define MAX_H 1000000000

using namespace std;
int N, M, in, s_h, e_h, height, highest = 0, result = 0;
int trees[MAX_N];
long long sums[MAX_N];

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

int min_idx_higher_h(int h) {
    int s_i = 0, e_i = N - 1, idx, rst = N-1;

    while (s_i <= e_i) {
        idx = (s_i + e_i) / 2;

        if (h < trees[idx]) {
            rst = idx;
            e_i = idx - 1;
        } else {
            s_i = idx + 1;
        }
    }
    return rst;
}

// M 미터 나무 가져갈 조건 true / false 함수
bool overM(int h) {
    int min_idx = min_idx_higher_h(h);
    long long tree_nums = N - min_idx;
    long long lower_bound = min_idx > 0 ? sums[min_idx - 1] : 0;
    long long uncut_sum = sums[N-1] - lower_bound;
    long long cut_sum = uncut_sum - (tree_nums * h);
    return cut_sum >= M;
}

// 바이너리 서치(파라메트릭 서치) 함수
void height_p_search() {
    s_h = 0, e_h = min(MAX_H, highest);

    while (s_h <= e_h) {
        height = (s_h + e_h) / 2;

        if (overM(height)) {
            result = height;
            s_h = height + 1;
        } else {
            e_h = height - 1;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    N = fast_input();
    M = fast_input();

    for (int i=0; i < N; i++) {
        in = fast_input();
        trees[i] = in;
    }
    sort(trees, trees + N);
    highest = trees[N-1];
    transform(trees, trees + N, sums, [](int x) { return static_cast<long long>(x); });

    // 누적합 만들기
    for (int i = 1; i < N; i++) {
        sums[i] += sums[i-1];
    }
    height_p_search();
    cout << result;
    return 0;
}
