#include <iostream>
#include <vector>
#define YES "YES"
#define NO "NO"

using namespace std;
int n, m, oprt, a, b;

int find(vector<int>& root, int n) {
    if (root[n] < 0) return n; // 루트 노드의 루트 노드(부모)는 없으므로 음수로 설정(음수 절대값이 집합 크기)
    root[n] = find(root, root[n]); // 1(루트) <- 3 <- 7(리프) 이라면, find(7) == find(3) == find(1) == 1
    return root[n];
}

void union_f(vector<int>& root, int a, int b) {
    a = find(root, a);
    b = find(root, b);
    if (a == b) return; // 루트가 같으면 이미 같은 집합
    root[a] += root[b]; // 루트가 다르면 a의 루트에 다른 집합의 크기까지 포함하고,
    root[b] = a; // 한 집합으로 합쳐진 b의 루트는 a의 루트로 변경
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> n >> m;
    vector<int> root(n+1, -1);
    for (int i = 0; i < m; i++) {
        cin >> oprt >> a >> b;
        if (!oprt) union_f(root, a, b);
        else find(root, a) == find(root, b) ? cout << YES << '\n' : cout << NO << '\n';
    }
    return 0;
}
