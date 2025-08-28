#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int N, K, before, after, twice;
struct QNode {
    int time;
    int node;
};
QNode now;
auto cmp = [](QNode a, QNode b) {
    return a.time > b.time;
};
bool visited[100001] = { false };

void bfs(int s, int e) {
    queue<QNode> q;
    q.push({0, s});
    visited[s] = true;

    while (!q.empty()) {
        now = q.front(); q.pop();
        if (now.node == e) { cout << now.time; return; }
        before = now.node - 1;
        after = now.node + 1;
        twice = now.node * 2;

        if (twice <= 100000 && !visited[twice]) {
            q.push({now.time, twice});
            visited[twice] = true;
        }
        if (before >= 0 && !visited[before]) {
            q.push({now.time + 1, before});
            visited[before] = true;
        }
        if (after <= 100000 && !visited[after]) {
            q.push({now.time + 1, after});
            visited[after] = true;
        }
    }
}

void dijkstra(int s, int e) {
    priority_queue<QNode, vector<QNode>, decltype(cmp)> pq(cmp);
    vector<int> time(100001, INT_MAX); time[s] = 0;
    pq.push({time[s], s});
    while (!pq.empty()) {
        now = pq.top(); pq.pop();
        if (now.time > time[now.node]) continue;

        if (now.node - 1 >= 0 && time[now.node - 1] > time[now.node] + 1) {
            time[now.node - 1] = time[now.node] + 1;
            pq.push({time[now.node - 1], now.node -1});
        }
        if (now.node + 1 <= 100000 && time[now.node + 1] > time[now.node] + 1) {
            time[now.node + 1] = time[now.node] + 1;
            pq.push({time[now.node + 1], now.node +1});
        }
        if (now.node * 2 <= 100000 && time[now.node * 2] > time[now.node]) {
            time[now.node * 2] = time[now.node];
            pq.push({time[now.node * 2], now.node *2});
        }
    }
    cout << time[e];
}

int main() {
    cin >> N >> K;
    // dijkstra(N, K);
    bfs(N, K);
    return 0;
}