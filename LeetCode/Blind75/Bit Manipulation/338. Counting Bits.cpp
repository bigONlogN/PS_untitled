#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <bitset>

using namespace std;

void countBit1(int n, vector<int>& result) {
    int count, num;
    for (int i = 0; i <= n; i++) {
        count = 0, num = i;
        while (num > 0) {
            count += num & 1;
            num >>= 1;
        }
        result.push_back(count);
    }
}

void countBit2(int n, vector<int>& result) {
    bitset<17> bs;
    for (int i = 0; i <= n; i++) {
        bs = i;
        result.push_back(bs.count());
    }
}

vector<int> countBits(int n) {
    vector<int> result;
    result.reserve(n + 1);
    countBit1(n, result);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    countBits(30);
    return 0;
}
