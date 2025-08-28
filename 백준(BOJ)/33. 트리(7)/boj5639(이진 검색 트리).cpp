#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> pre;
int in;

void pre_to_post(const vector<int>& pre, int pre_s, int pre_e) {
    if (pre_s > pre_e) return;
    int root = pre[pre_s], rc_s = pre_e + 1;

    // https://chanhuiseok.github.io/posts/algo-55/
    auto it_over_root = upper_bound(pre.begin() + pre_s + 1, pre.begin() + pre_e + 1, root);
    rc_s = it_over_root - pre.begin();

    pre_to_post(pre, pre_s + 1, rc_s - 1);
    pre_to_post(pre, rc_s, pre_e);
    cout << root << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    pre.reserve(10001);
    while (cin >> in) pre.push_back(in);
    pre_to_post(pre, 0, pre.size() - 1);
    return 0;
}
