#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
int n, root[101];
double ix, iy, result = 0, temp_d;
struct POSITION { double x, y; };
struct EDGE { int st1, st2; double w; };

double distance(double x1, double y1, double x2, double y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

int find(int n) {
    if (root[n] == 0) return n;
    root[n] = find(root[n]);
    return root[n];
}

bool has_connection_union(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return true;
    a < b ? root[b] = a : root[a] = b;
    return false;
}

int main() {
    cin >> n;
    vector<POSITION> stars(n);
    vector<EDGE> edges;
    for (int i = 0; i < n; i++) {
        cin >> ix >> iy;
        stars[i] = POSITION{ix, iy};
    }
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++) {
            temp_d = distance(stars[i].x, stars[i].y, stars[j].x, stars[j].y);
            edges.push_back(EDGE{i+1, j+1, temp_d});
        }

    sort(edges.begin(), edges.end(), [](const EDGE& e1, const EDGE& e2) {
        return e1.w < e2.w;
    });
    for (auto e : edges)
        if (!has_connection_union(e.st1, e.st2)) result += e.w;
    cout << result;
    return 0;
}
