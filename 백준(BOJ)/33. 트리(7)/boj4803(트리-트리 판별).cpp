#include <iostream>
#include <vector>
#define CASE_N_1 "A forest of "
#define CASE_N_2 " trees."
#define CASE_ONE "There is one tree."
#define CASE_NO "No trees."

using namespace std;
int n, m, u, v, result, case_num = 1;

// 사이클 여부 확인(유니온 파인드-disjoint set 으로 다시 풀어보기)
bool has_cycle_dfs(const vector<int>* edge, bool* vst, int now, int parent) {
    vst[now] = true;
    for (auto neighbor: edge[now]) {
        if (neighbor == parent) continue;
        if (vst[neighbor]) return true;
        if (has_cycle_dfs(edge, vst, neighbor, now)) return true;
        // return has_cycle_dfs(edge, vst, neighbor, now)
        // 으로 구현하면 현재 이웃노드에서 사이클이 없으면 false 반환하고 끝내버림. 반복문내 다른 이웃노드 사이클 모두 확인하고 사이클 없을 시 false 리턴
    }
    return false;
}

int find_trees(const vector<int>* edge) {
    int tree_count = 0;
    bool vst[501] = {false};
    for (int i=1; i <= n; i++) // 간선있는 노드만 순환하면 간선 없는 크기 1인 노드가 트리 개수로 포함 안됨
        if (!vst[i] && !has_cycle_dfs(edge, vst, i, 0)) tree_count++;
    return tree_count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    while (true) {
        cin >> n >> m;
        if (!n && !m) return 0;
        vector<int> edge[501];
        for (int i = 0; i < m; i++) {
            cin >> u >> v;
            edge[u].push_back(v); edge[v].push_back(u);
        }
        result = find_trees(edge);
        cout << "Case " << case_num++ << ": ";
        if (result > 1) cout << CASE_N_1 << result << CASE_N_2 << '\n';
        else if (result == 1) cout << CASE_ONE << '\n';
        else cout << CASE_NO << '\n';
    }
}
