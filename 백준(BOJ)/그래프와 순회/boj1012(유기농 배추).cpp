#include<iostream>
#include<vector>
using namespace std;

struct Coord { int x, y; };
int T, M, N, K, u, v, worm;
Coord dir[4] = {
    { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }
};

bool unVisited(const vector<Coord>& cabbage, const vector<vector<bool>>& vst) {
    for (const auto& c : cabbage) {
        if (!vst[c.x][c.y]) {
            u = c.x;
            v = c.y;
            return true;
        }
    }
    return false; // 모든 지점 방문된 경우
}

void dfs(const Coord& n, vector<vector<bool>>& vst, const vector<vector<bool>>& field) {
    vst[n.x][n.y] = true;
    for (int i = 0; i < 4; i++) {
        Coord neighbor = { n.x + dir[i].x, n.y + dir[i].y }; // 재귀 깊이가 깊어지면, 전역변수를 사용했을 때 사이드이펙 발생
        if (0 <= neighbor.x && neighbor.x < M && 0 <= neighbor.y && neighbor.y < N && field[neighbor.x][neighbor.y] && !vst[neighbor.x][neighbor.y])
            dfs(neighbor, vst, field);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cin >> T;
    while (T--) {
        worm = 0;
        cin >> M >> N >> K;
        vector<vector<bool>> field(M, vector<bool>(N, false));
        vector<vector<bool>> vst(M, vector<bool>(N, false));
        vector<Coord> cabbage;
        cabbage.reserve(K);
        for (int i = 0; i < K; i++) {
            cin >> u >> v;
            field[u][v] = true;
            cabbage.push_back({u, v});
        }

        while (unVisited(cabbage, vst)) {
            worm++;
            dfs({ u, v }, vst, field);
        }
        cout << worm << '\n';
    }
    return 0;
}
