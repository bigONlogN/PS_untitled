#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;
int N, M, in, s_i, e_i, f_i;
vector<int> sorted;
string result;

void b_search(int a) {
    bool rst = false;
    s_i = 0;
    e_i = N-1;

    while (true) {
        if (s_i > e_i) break;
        f_i = (s_i + e_i) / 2;

        if (sorted[f_i] < a) {
            s_i = f_i + 1;
        } else if (sorted[f_i] > a) {
            e_i = f_i - 1;
        } else {
            rst = true;
            break;
        }
    }
    result += (rst ? "1\n" : "0\n");
}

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

int main(int argc, const char * argv[]) {
    N = fast_input();
    for (int i = 0; i < N; i++) {
        in = fast_input();
        sorted.push_back(in);
    }
    sort(sorted.begin(), sorted.end());

    M = fast_input();
    for (int i = 0; i < M; i++) {
        in = fast_input();
        b_search(in);
    }
    printf("%s", result.c_str());
    return 0;
}
