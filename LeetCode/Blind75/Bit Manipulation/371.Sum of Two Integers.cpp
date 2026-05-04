#include <iostream>
using namespace std;

int getSum(int a, int b) {
    cout << a << ", " << b << '\n';
    return !b ? a : getSum(a^b, (a&b) << 1);
}

int main() {
    getSum(1, 1048575); // 1, 1048575(2^20-1)
    return 0;
}