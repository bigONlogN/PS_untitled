#include <iostream>
#include <string>
#include <queue>
using namespace std;

int result = 0;

inline void bfs(const vector<int> edge[], vector<bool>& visited, int cur) {
    queue<int> q;
    q.push(cur);
    visited[cur] = true;
    while (!q.empty()) {
        cur = q.front(); q.pop();
        for (auto neighbor: edge[cur])
            if (!visited[neighbor]) {
                q.push(neighbor);
                visited[neighbor] = true;
            }
    }
}

inline void dfs(const vector<int> edge[], vector<bool>& visited, int cur) {
    visited[cur] = true;
    for (auto neighbor: edge[cur])
        if (!visited[neighbor])
            dfs(edge, visited, neighbor);
}

inline int findCircleNum(vector<vector<int>>& isConnected) {
    int n = isConnected.size();
    vector<int> edge[200];
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (isConnected[i][j]) {
                edge[i].push_back(j);
                edge[j].push_back(i);
            }
    for (int i = 0; i < n; i++)
        if (!visited[i]) {
            bfs(edge, visited, i);
            result++;
        }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
