#include <iostream>
#include <vector>
#include <map>
using namespace std;
int n;
map<int, int> in_val_to_idx;

void pre(const vector<int>& in, const vector<int>& post, int in_s, int in_e, int post_s, int post_e) {
    int root_v, in_root_idx, left_num, right_num;
    if (in_s > in_e || post_s > post_e) return;

    // pre -> root, left, right
    root_v = post[post_e];
    cout << root_v << ' ';

    in_root_idx = in_val_to_idx[root_v];
    left_num = in_root_idx - in_s; // 7
    right_num = in_e - in_root_idx; // 11-7 = 4

    // left sub tree
    pre(
        in, post,
        in_s,in_e - right_num -1,
        post_s,post_e - right_num -1
    );
    // right sub tree
    pre(
        in, post,
        in_s + left_num + 1, in_e,
        post_s + left_num, post_e - 1
    );
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> n;
    vector<int> in(n); vector<int> post(n);
    for (int i = 0; i < n; i++) { cin >> in[i]; in_val_to_idx[in[i]] = i; }
    for (int i = 0; i < n; i++) cin >> post[i];
    pre(in, post,0, n-1, 0, n-1);
    return 0;
}

