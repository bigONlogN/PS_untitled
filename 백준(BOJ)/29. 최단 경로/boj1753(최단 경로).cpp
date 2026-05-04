#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#define MAX_DIST "INF"
using namespace std;

struct Edge {
    int next, w;
};
int V, E, K, u, v, w;

struct QNode {
    int dist, node;
};
auto cmp = [](QNode a, QNode b) {
    return a.dist > b.dist;
};
priority_queue<QNode, vector<QNode>, decltype(cmp)> pq(cmp);
QNode now;
string result;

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
    ios::sync_with_stdio(false);
    cout.tie(nullptr);

    V = fast_input(); E = fast_input(); K = fast_input();
    result.reserve(V * 7);
    vector<int> dist(V+1, INT_MAX); dist[K] = 0;
    vector<Edge> edge[V+1];

    for(int i = 0; i < E; i++) {
        u = fast_input(); v = fast_input(); w = fast_input();
        edge[u].push_back({v, w});
    }

    vector<bool> visited(V+1, false);

    pq.push({dist[K], K});
    while (!pq.empty()) {
        now = pq.top(); pq.pop();
        if (visited[now.node]) continue;
        visited[now.node] = true;

        for (auto [next, w] : edge[now.node]) {
            if (dist[next] > dist[now.node] + w) {
                dist[next] = dist[now.node] + w;
                pq.push({dist[next], next});
            }
        }
    }

    for (int i = 1; i <= V; i++) {
        if (dist[i] != INT_MAX) result += to_string(dist[i]) + '\n';
        else result += string(MAX_DIST) + '\n';
    }
    cout << result;
    return 0;
}