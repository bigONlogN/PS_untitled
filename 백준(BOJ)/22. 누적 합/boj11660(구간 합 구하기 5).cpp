#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

struct Coord {
    int si, sj, ei, ej;
};
int N, in, si, sj, ei, ej;
int M, sum[1025][1025];
vector<Coord> coords;
ostringstream oout;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    coords.reserve(M);

    for (int i=0; i<=N; i++) {
        sum[0][i] = 0;
        sum[i][0] = 0;
    }

    for (int i=1; i<=N; i++) {
        for (int j=1; j<=N; j++) {
            cin >> in;
            sum[i][j] = sum[i][j-1] + sum[i-1][j] - sum[i-1][j-1] + in;
        }
    }

    for (int i=0; i<M; i++) {
        cin >> si >> sj >> ei >> ej;
        coords.push_back({si, sj, ei, ej});
    }

    for (const auto& c : coords) {
        oout << sum[c.ei][c.ej] - sum[c.ei][c.sj-1] - sum[c.si-1][c.ej] + sum[c.si-1][c.sj-1] << '\n';
    }

    cout << oout.str();
}
