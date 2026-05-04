#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <bitset>

using namespace std;

int hammingWeight(int n) {
    short result = 0;
    while (n != 0) {
        result += n & 1;
        n >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
