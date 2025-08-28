#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int N, M, R, u, v, cnt = 1;
vector<int> edge[100001];
int vst[100001];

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

void dfs(const int n) {
    vst[n] = cnt++;

    for (int i = 0; i < edge[n].size(); i++)
        if (!vst[edge[n][i]])
            dfs(edge[n][i]);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);

    N = fast_input();
    M = fast_input();
    R = fast_input();

    for (int i = 0; i < M; i++) {
        u = fast_input();
        v = fast_input();
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    for(int i = 1; i <= N; i++)
        sort(edge[i].begin(), edge[i].end());

    dfs(R);
    for (int i = 1; i <= N; i++) cout << vst[i] << '\n';
    return 0;
}
