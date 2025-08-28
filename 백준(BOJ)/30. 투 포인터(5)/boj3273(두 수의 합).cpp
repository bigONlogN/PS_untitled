#include <iostream>
#include <algorithm>
using namespace std;
int n, x, a, arr[100001], s = 0, e, sum, rst = 0;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> n;
    e = n-1;
    for (int i = 0; i < n; i++) {
        cin >> a;
        arr[i] = a;
    }
    cin >> x;
    sort(arr, arr + n);
    while (s < e) {
        sum = arr[s] + arr[e];
        if (sum == x) {
            rst++;
            s++;
            e--;
        } else if (sum > x) e--;
        else s++;
    }
    cout << rst;
    return 0;
}
