#include<iostream>
#include<vector>
#include<queue>
#include<string>
using namespace std;

int N, M, A, B, zero_idgr_idx;
string result;
queue<int> q;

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

    N = fast_input();
    M = fast_input();
    result.reserve(N * 5);
    vector<int> edge[N+1];
    vector<int> indegree(N+1);

    for(int i = 1; i <= M; i++) {
        A = fast_input();
        B = fast_input();
        edge[A].push_back(B);
        indegree[B]++;
    }

    for (int i = 1; i <= N; i++)
        if (indegree[i] == 0) q.push(i);

    while (!q.empty()) {
        zero_idgr_idx = q.front();
        q.pop();
        result += to_string(zero_idgr_idx) + ' ';
        for (auto neighbor_idx : edge[zero_idgr_idx]) {
            if (--indegree[neighbor_idx] == 0) q.push(neighbor_idx);
        }
    }
    cout << result;
    return 0;
}
