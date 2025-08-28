#include <cstdio>
#include <vector>
#include <algorithm>
#define COST_MAX 10000001
using namespace std;
int V, E, a, b, c, result = COST_MAX;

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
    V = fast_input(); E = fast_input();
    vector<vector<int>> dist(V+1, vector<int>(V+1, COST_MAX));
    for (int i = 0; i < E; i++) {
        a = fast_input(); b = fast_input(); c = fast_input();
        dist[a][b] = c;
    }
    for (int mid = 1; mid <= V; mid++)
        for (int s = 1; s <= V; s++)
            for (int e = 1; e <= V; e++)
                dist[s][e] = min(dist[s][e], dist[s][mid] + dist[mid][e]);

    for (int i = 1; i <= V; i++) result = min(result, dist[i][i]);
    printf("%d", result == COST_MAX ? -1 : result);
    return 0;
}
