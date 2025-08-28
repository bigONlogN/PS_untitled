#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;
int T, F, f_idx = 1;
string frd1, frd2, result;
map<string, int> fmap; // 디폴트 value: 0

int find(vector<int>& root, int n) {
    if (root[n] < 0) return n;
    root[n] = find(root, root[n]);
    return root[n];
}

void union_f(vector<int>& root, int a, int b) {
    a = find(root, a);
    b = find(root, b);
    if (a == b) return;
    root[a] += root[b];
    root[b] = a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> T;
    while (T--) {
        cin >> F;
        vector<int> root(200001, -1);
        result.clear(); result.reserve(7 * F + 1);
        for (int i = 0; i < F; i++) {
            cin >> frd1 >> frd2;
            if (!fmap[frd1]) fmap[frd1] = f_idx++; // 유저에 고유번호 없으면 부여
            if (!fmap[frd2]) fmap[frd2] = f_idx++;
            union_f(root, fmap[frd1], fmap[frd2]); // 두 유저 고유번호를 합집합 처리
            result += to_string(-1 * root[find(root, fmap[frd1])]) + '\n';
        }
        cout << result;
    }
    return 0;
}
