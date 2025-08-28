#include <iostream>
#include <cstring>
using namespace std;
int T, N , M, a, b, root[1001], result;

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

int find(int n) {
    if (root[n] == 0) return n;
    root[n] = find(root[n]);
    return root[n];
}

bool has_connection_union(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return true;
    a < b ? root[b] = a : root[a] = b;
    return false;
}

int main() {
    T = fast_input();
    while (T--) {
        N = fast_input(); M = fast_input();
        result = 0;
        memset(root, 0, sizeof(int)*(1001));
        for (int i = 0; i < M; i++) {
            a = fast_input(); b = fast_input();
            if (!has_connection_union(a, b)) result++;
        }
        cout << result << '\n';
    }
    return 0;
}
