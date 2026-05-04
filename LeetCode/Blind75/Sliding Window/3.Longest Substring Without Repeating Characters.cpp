#include <iostream>
#include <algorithm>
#include <bitset>

using namespace std;

void addChar(bitset<128>& bs, char c) {
    int idx = c - ' ';
    bs.set(idx);
}

void removeChar(bitset<128>& bs, char c) {
    int idx = c - ' ';
    bs.reset(idx);
}

int getLength(bitset<128>& bs) {
    return bs.count();
}

bool isDuplicated(bitset<128>& bs, char c) {
    int idx = c - ' ';
    return bs.test(idx);
}

short s_max(int a, int b) {
    return a > b ? a : b;
}

int lengthOfLongestSubstring(string s) {
    short max_result = 0;
    int slen = s.length(), l = 0;
    bitset<128> bs; bs.reset();
    for (int r = 0; r < slen; r++) {
        char c = s[r];
        while (isDuplicated(bs, c) && l < r)
            removeChar(bs, s[l++]);
        addChar(bs, c);
        max_result = s_max(max_result, r - l + 1);
    }
    return max_result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cout << lengthOfLongestSubstring("pwwkew");
    return 0;
}
