#include <iostream>
#include <vector>
#include <algorithm>
#define COST_MAX 10000001
using namespace std;
int n, m, a, b, c;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    cin >> n >> m;
    vector<vector<int>> dist(n+1, vector<int>(n+1, COST_MAX));
    for (int i = 1; i <= n; i++) dist[i][i] = 0;
    for (int i = 0; i < m; i++) {
        cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b], c);
    }

    for (int mid = 1; mid <= n; mid++)
        for (int s = 1; s <= n; s++)
            for (int e = 1; e <= n; e++)
                dist[s][e] = min(dist[s][e], dist[s][mid] + dist[mid][e]);

    for (int s = 1; s <= n; s++) {
        for (int e = 1; e <= n; e++) cout << (dist[s][e] >= COST_MAX ? 0 : dist[s][e]) << " ";
        cout << '\n';
    }
    return 0;
}
