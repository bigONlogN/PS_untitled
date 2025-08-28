#include<iostream>
#include<map>
#include<queue>
using namespace std;

struct Node {
    int num, tries;
};

map<int, int> warp;
int N, M, x, y, result = 0;
bool visited[101];

Node warped(const Node& n) {
    if (warp[n.num]) return { warp[n.num], n.tries + 1 };
    else return { n.num, n.tries + 1 };
}

void bfs(Node n) {
    queue<Node> q;
    q.push(n);
    visited[n.num] = true;

    while (!q.empty()) {
        n = q.front();
        q.pop();
        for (int i = 1; i <= 6; i++) {
            Node newN = warped({ n.num + i, n.tries });
            if (1 < newN.num && newN.num <= 100 && !visited[newN.num]) {
                if (newN.num == 100) {
                    result = newN.tries;
                    return;
                }
                q.push(newN);
                visited[n.num + i] = true;
                visited[newN.num] = true;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> N >> M;
    for (int i = 0; i < N + M; i++) {
        cin >> x >> y;
        warp[x] = y;
    }
    bfs({1, 0} );
    cout << result;
    return 0;
}
