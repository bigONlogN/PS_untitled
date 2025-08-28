#include <iostream>
#include <algorithm>

using namespace std;
int k;
long long N, s_val, e_val, value, result = 0;

bool predicate_over_k(long long _value) {
    long long idx = 0;
    for (int i = 1; i <= N; i++) {
        long long quotient = _value / i;
        if (quotient == 0) break;
        idx += min(N, quotient);
    }
    return idx >= k;
}

void value_of_idx_k() {
    s_val = 1, e_val = N * N;

    while (s_val <= e_val) {
        value = (s_val + e_val) / 2;

        if (predicate_over_k(value)) {
            result = value;
            e_val = value - 1;
        } else {
            s_val = value + 1;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> N >> k;
    value_of_idx_k();
    cout << result;
    return 0;
}
