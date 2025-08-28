#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;
int N, S, a, arr[100001], s = 0, e = 0, sum = 0, rst = INT_MAX;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> N >> S;
    for (int i = 0; i < N; i++) {
        cin >> a;
        arr[i] = a;
    }
    // [s, e) 로 구현 s == e 면 원소 0개
    while (e <= N) {
        if (sum >= S) {
            rst = min(rst, e-s);
            sum -= arr[s++];
        }
        else if (e == N) break;
        else sum += arr[e++];
        // cout << sum << ' ' << rst << '\n';
    }
    cout << (rst == INT_MAX ? 0 : rst);
    return 0;
}
