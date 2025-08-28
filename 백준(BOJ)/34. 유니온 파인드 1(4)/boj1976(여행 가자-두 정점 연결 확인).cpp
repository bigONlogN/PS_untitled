#include <iostream>
#include <vector>
using namespace std;
int N, M, in, group;

int find(vector<int>& root, int n) {
    if (root[n] < 0) return n;
    root[n] = find(root, root[n]);
    return root[n];
}

void union_f(vector<int>& root, int a, int b) {
    a = find(root, a);
    b = find(root, b);
    if (a == b) return;
    root[a] += root[b];
    root[b] = a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> N >> M;
    vector<int> root(N+1, -1);

    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {
            cin >> in;
            if (in && i <= j) union_f(root, i, j);
        }

    cin >> in;
    group = find(root, in);
    for (int i = 1; i < M; i++) {
        cin >> in;
        if (find(root, in) != group) {
            cout << "NO";
            return 0;
        }
    }
    cout << "YES";
    return 0;
}
