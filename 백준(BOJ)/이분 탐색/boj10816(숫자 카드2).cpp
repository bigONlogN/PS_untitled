#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;
int N, M, in;
unordered_map<int, int> card_map;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> N;
    for (int i=0; i < N; i++) {
        cin >> in;
        card_map[in]++;
    }

    cin >> M;
    for (int i=0; i < M; i++) {
        cin >> in;
        cout << to_string(card_map[in]) << ' ';
    }
    return 0;
}
