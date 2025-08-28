#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Edge {
    int next, w;
};
int N, E, v1, v2, u, v, w, v1_first_path, v2_first_path;
vector<int> nodes;
struct QNode {
    int dist;
    int node;
};
auto cmp = [](QNode a, QNode b) {
    return a.dist > b.dist;
};
QNode now;
vector<Edge> edge[801];

vector<int> dijkstra(int s) {
    priority_queue<QNode, vector<QNode>, decltype(cmp)> pq(cmp);
    vector<int> dist(N+1, INT_MAX); dist[s] = 0;
    pq.push({dist[s], s});
    while (!pq.empty()) {
        now = pq.top(); pq.pop();

        if (now.dist > dist[now.node]) continue;
        for (auto [next, w] : edge[now.node]) {
            if (dist[next] > dist[now.node] + w) {
                dist[next] = dist[now.node] + w;
                pq.push({dist[next], next});
            }
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> N >> E;
    for(int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        edge[u].push_back({v, w});
        edge[v].push_back({u, w});
    }
    cin >> v1 >> v2;
    vector<int> v1_dist = dijkstra(v1);
    vector<int> v2_dist = dijkstra(v2);

    u = v1_dist[1]; v = v1_dist[v2]; w = v2_dist[N];
    if (u == INT_MAX || v == INT_MAX || w == INT_MAX) v1_first_path = INT_MAX;
    else v1_first_path = u + v + w;

    u = v2_dist[1]; v = v2_dist[v1]; w = v1_dist[N];
    if (u == INT_MAX || v == INT_MAX || w == INT_MAX) v2_first_path = INT_MAX;
    else v2_first_path = u + v + w;

    if (v1_first_path == INT_MAX && v2_first_path == INT_MAX) cout << -1;
    else cout << min(v1_first_path, v2_first_path);
    return 0;
}