#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;
int N, C, in, longest_dist, s_d, e_d, dist, result = 0;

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

bool install_over_C_by_dist(const vector<int> &home, int _dist) {
    int wifi_num = 1, prev_position = home[0];

    for (int i = 1; i < home.size(); i++) {
        if (home[i] - prev_position >= _dist) {
            prev_position = home[i];
            wifi_num++;

            if (wifi_num >= C) return true;
        }
    }
    return false;
}

// 바이너리 서치(파라메트릭 서치) 함수
void p_search(const vector<int> &home) {
    s_d = 1, e_d = longest_dist;

    while (s_d <= e_d) {
        dist = (s_d + e_d) / 2;

        if (install_over_C_by_dist(home, dist)) {
            result = max(result, dist);
            s_d = dist + 1;
        } else {
            e_d = dist - 1;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    N = fast_input();
    C = fast_input();

    vector<int> home(N);
    for (int i = 0; i < N; i++) {
        in = fast_input();
        home[i] = in;
    }
    sort(home.begin(), home.end());
    longest_dist = home.back() - home.front();
    p_search(home);
    cout << result;
    return 0;
}
