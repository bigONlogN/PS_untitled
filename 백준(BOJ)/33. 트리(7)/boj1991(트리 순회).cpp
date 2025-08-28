#include <iostream>
using namespace std;

char p, lc, rc;
int n, child[27][2];

int c_to_i(char c) {
    if (c == '.') return -1;
    return c - 'A';
}
void pre(int root) {
    cout << char(root + 'A');
    if (child[root][0] != -1) pre(child[root][0]);
    if (child[root][1] != -1) pre(child[root][1]);
}
void in(int root) {
    if (child[root][0] != -1) in(child[root][0]);
    cout << char(root + 'A');
    if (child[root][1] != -1) in(child[root][1]);
}
void post(int root) {
    if (child[root][0] != -1) post(child[root][0]);
    if (child[root][1] != -1) post(child[root][1]);
    cout << char(root + 'A');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> p >> lc >> rc;
        child[c_to_i(p)][0] = c_to_i(lc);
        child[c_to_i(p)][1] = c_to_i(rc);
    }
    pre(0); cout << '\n'; in(0); cout << '\n'; post(0);
    return 0;
}
