#include<iostream>
#include<vector>
#include<string>
#include<queue>
using namespace std;
priority_queue<int, vector<int>, greater<int>> pq;
int N, M, in, in2, problem, neighbor;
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

    N = fast_input(); M = fast_input();
    result.reserve(6 * N);
    vector<int> edge[N+1], indegree(N+1);

    for (int i = 0; i < M; i++) {
        in = fast_input(); in2 = fast_input();
        edge[in].push_back(in2);
        indegree[in2]++;
    }

    for(int i = 1; i <= N; i++)
        if (indegree[i] == 0) pq.push(i);

    while(!pq.empty()) {
        problem = pq.top(); pq.pop();
        result += to_string(problem) + ' ';
        for (int neighbor : edge[problem])
            if(--indegree[neighbor] == 0) pq.push(neighbor);
    }
    cout << result;
    return 0;
}
