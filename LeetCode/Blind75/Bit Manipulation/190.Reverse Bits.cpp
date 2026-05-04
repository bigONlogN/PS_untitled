#include <iostream>
#include <queue>
#include <sstream>
using namespace std;

int reverseBits(int n) {
    int result = 0, digit = 31;
    while (n != 0 && digit >= 0) {
        int bit = n & 1;
        result += bit << digit--; // n의 올라간 자리수의 숫자인 bit 은 높은 자리수부터 채운다
        n >>= 1; // n은 낮은 자리수에서 올라가고
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
