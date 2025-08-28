#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    unsigned int combination[10001];
    fill(combination, combination + 10001, INT_MAX);
    combination[0] = 0; // 0원을 위한 조합은 지불하지 않는 것이므로 코인 지불 수단이 0가지
    for (int money = 1; money <= amount; money++)
        for (auto coin : coins)
            if (money - coin >= 0)
                combination[money] = min(combination[money], combination[money - coin] + 1);
    return combination[amount] == INT_MAX ? -1 : combination[amount];
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
