#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

int n, p, c, w, neighbor_d, max_dist = 0, max_idx = 0;
struct Node {
    int dest, weight;
};

void bfs(const vector<Node>* edges, vector<int>& dist, vector<bool>& vst, int now) {
    queue<int> q;
    q.push(now);
    vst[now] = true;

    while (!q.empty()) {
        now = q.front(); q.pop();
        for (auto [neighbor, weight]: edges[now]) {
            if (!vst[neighbor]) {
                neighbor_d = dist[now] + weight;
                if (neighbor_d > max_dist) {
                    max_dist = neighbor_d;
                    max_idx = neighbor;
                }
                dist[neighbor] = neighbor_d;
                q.push(neighbor);
                vst[neighbor] = true;
            }
        }
    }
}

void dfs(const vector<Node>* edges, vector<int>& dist, vector<bool>& vst, int now) {
    vst[now] = true;

    for (auto [neighbor, weight] : edges[now]) {
        if (!vst[neighbor]) {
            neighbor_d = dist[now] + weight;
            if (neighbor_d > max_dist) {
                max_dist = neighbor_d;
                max_idx = neighbor;
            }
            dist[neighbor] = neighbor_d;
            dfs(edges, dist, vst, neighbor);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    cin >> n;
    vector<Node> edges[n+1];
    vector<int> dist(n+1, 0);
    vector<bool> vst(n+1, false);
    for (int i = 0; i < n-1; i++) {
        cin >> p >> c >> w;
        edges[p].push_back({c, w});
        edges[c].push_back({p, w});
    }

    bfs(edges, dist, vst, 1);
    vst.assign(n+1, false);
    dist.assign(n+1, 0);
    bfs(edges, dist, vst, max_idx);
    cout << max_dist;
    return 0;
}
