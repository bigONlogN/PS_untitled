#include <iostream>
#include <vector>
#include <climits>
using namespace std;
struct Edge { int dest, time; };
vector<Edge> edges[501];
int N, M, A, B, C;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    vector<long long> times(N + 1, INT_MAX); times[1] = 0;
    for (int i = 0; i < M; i++) {
        cin >> A >> B >> C;
        edges[A].push_back({B, C});
    }

    // edgeNum 반복 횟수만큼 엣지가 추가됨, N개 노드를 사이클 없이 최단거리 연결 엣지 수: N-1, N번째 실행에서 업데이트 되면 음수사이클 포함
    // 3중 포문으로 보이지만, edgeNum 반복문은 정점 수(V)만큼, 내부 두 포문은 edge 수(E)만큼 순환하므로  만큼, O(VE)
    for (int edgeNum = 1; edgeNum <= N; edgeNum++)
        for (int now = 1; now <= N; now++)
            for (auto [neighbor, time] : edges[now])
                if (times[now] != INT_MAX && times[now] + time < times[neighbor]) {
                    times[neighbor] = times[now] + time;
                    if (edgeNum == N) { cout << -1; return 0; }
                }

    for (int i = 2; i <= N; i++) cout << ((times[i] == INT_MAX) ? -1 : times[i]) << '\n';
    return 0;
}
