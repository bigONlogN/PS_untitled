#include <iostream>
#include <queue>

using namespace std;
// 오름차순
auto cmp = [](int a, int b) {
    return a > b;
};
int N, in;
priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);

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

int main() {
    N = fast_input();
    for (register int i = 0; i < N; i++) {
        in = fast_input();
        pq.push(in);
    }
    for (register int i = 0; i < N * (N-1); i++) {
        in = fast_input();
        if (pq.top() > in) continue;
        // N+1 번째 입력부터는 현재 PQ의 가장 작은 수보다 큰 수가 들어오면 가장 작은 수를 제거하고 해당 수를 추가
        pq.push(in);
        pq.pop();
    }
    cout << pq.top();
    return 0;
}
