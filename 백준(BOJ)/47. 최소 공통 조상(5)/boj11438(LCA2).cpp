#include <iostream>
#include <queue>
#include <vector>
#include <string>
#define MAX_NODES 100000
#define MAX_DEPTH 17
using namespace std;
int N, M, in1, in2, deep, shallow;
vector<int> edge[MAX_NODES+1];
int ancestor[MAX_NODES+1][MAX_DEPTH+1];
int depth[MAX_NODES+1];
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

void treeDepthBFS(int now) {
    queue<int> q;
    q.push(now);
    while (!q.empty()) {
        now = q.front(); q.pop();
        for (auto neighbor: edge[now]) {
            if (!depth[neighbor]) {
                ancestor[neighbor][0] = now;
                depth[neighbor] = depth[now] + 1;
                q.push(neighbor);
            }
        }
    }
}

void treeDepthDFS(int now) {
    for (auto neighbor: edge[now])
        if (!depth[neighbor]) {
            ancestor[neighbor][0] = now;
            depth[neighbor] = depth[now] + 1;
            treeDepthDFS(neighbor);
        }
}

void makeAncestor() {
    for (int pow = 1; pow <= MAX_DEPTH; pow++)
        for (int i = 1; i <= N; i++)
            if (ancestor[i][pow-1])
                ancestor[i][pow] = ancestor[ancestor[i][pow-1]][pow-1];
}

void lcs(int d, int s) {
    // 두 노드 깊이 차 없애기
    for (int pow = MAX_DEPTH; pow >= 0; pow--)
        if (depth[d] - depth[s] >= (1 << pow)) d = ancestor[d][pow];

    // 공통 조상 찾기
    for (int pow = MAX_DEPTH; pow >= 0; pow--) {
        if (ancestor[d][pow] != 0 && ancestor[d][pow] != ancestor[s][pow]) {
            d = ancestor[d][pow];
            s = ancestor[s][pow];
        }
        if (d == s) { result += to_string(d) + '\n'; return; } // 깊이 차 없애면서, 깊은 노드의 조상이 s인 경우
        if (ancestor[d][0] == ancestor[s][0]) { result += to_string(ancestor[d][0]) + '\n'; return; } // 공통 조상 찾은 경우
    }
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    N = fast_input();
    for(int i = 0; i < N-1; i++) {
        in1 = fast_input(); in2 = fast_input();
        edge[in1].push_back(in2);
        edge[in2].push_back(in1);
    }
    depth[1] = 1; // 루트 노드 깊이 1로 설정
    treeDepthBFS(1); // 트리 생성 treeDepthDFS(1);
    makeAncestor(); // 모든 뎁스 설정
    M = fast_input();
    result.reserve(M * 7);
    for(int i = 0; i < M; i++) {
        deep = fast_input(); shallow = fast_input();
        if (depth[deep] < depth[shallow]) swap(deep, shallow);
        lcs(deep, shallow);
    }
    cout << result;
    return 0;
}
