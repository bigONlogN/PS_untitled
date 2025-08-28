#include <iostream>
using namespace std;

int N, K;
const int divn = 1000000007;
long long result = 1;

long long pow(long long base, int exp) {
    if (exp == 1) return base;
    if (exp == 0) return 1;

    long long newPow = pow(base * base % divn, exp / 2) % divn;
    if (exp % 2 == 1) {
        newPow = (newPow * base) % divn;
    }
    return newPow;
}

long long factorial(int N) {
    long long facto = 1;
    if (N <= 1) return 1;

    for (int i = 2; i <= N; i++) {
        facto = (facto * i) % divn;
    }
    return facto;
}

int main(int argc, const char * argv[]) {
    cin >> N >> K;
    for (int i = 0; i <= K-1; i++) {
        result = result * (N - i) % divn;
    }
    cout << (result * pow(factorial(K), divn - 2)) % divn;
    return 0;
}
