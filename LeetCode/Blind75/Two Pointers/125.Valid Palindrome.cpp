#include <iostream>
#include <queue>
#include <sstream>
#define UPPER_TO_LOWER 32
using namespace std;


bool cmp(char c1, char c2) {
    if ('A' <= c1 && c1 <= 'Z') c1 += UPPER_TO_LOWER;
    if ('A' <= c2 && c2 <= 'Z') c2 += UPPER_TO_LOWER;
    return c1 == c2;
}

bool isPalindrome(string s) {
    int st = 0, e = s.length() -1;
    char st_c, e_c;

    while (st < e) {
        st_c = s[st];
        while (('A' > st_c || st_c > 'z' || 'Z' < st_c && st_c < 'a') && !('0' <= st_c && st_c <= '9') && st < e) {
            st++;
            st_c = s[st];
        }

        e_c = s[e];
        while (('A' > e_c || e_c > 'z' || 'Z' < e_c && e_c < 'a') && !('0' <= e_c && e_c <= '9') && st < e) {
            e--;
            e_c = s[e];
        }
        if (!cmp(st_c, e_c)) return false;
        st++;
        e--;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
