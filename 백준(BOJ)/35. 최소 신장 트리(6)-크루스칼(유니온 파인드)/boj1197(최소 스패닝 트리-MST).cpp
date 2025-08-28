#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int V, E, A, B, C, root[10001];
long long result = 0;
struct EDGE {
    int p1, p2; long long w;
};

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
    V = fast_input(), E = fast_input();
    vector<EDGE> edges; edges.reserve(E);
    for (int i = 0; i < E; i++) {
        A = fast_input(), B = fast_input(), C = fast_input();
        edges.push_back(EDGE{A, B, C});
    }
    sort(edges.begin(), edges.end(), [](const EDGE& a, const EDGE& b) {
        return a.w < b.w;
    });
    for (auto e : edges)
        if (!has_connection_union(e.p1, e.p2)) result += e.w;
    cout << result;
    return 0;
}
