#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

class Solution {
public:
    void countPalindrome(const string& s, int l, int r, int& result) {
        while (0 <= l && r < s.length()) {
            if (s[l--] != s[r++]) return;
            result++;
        }
    }

    int countSubstrings(string s) {
        int len = s.length(), result = 0;
        for (int i = 0; i < len; i++) {
            countPalindrome(s, i, i, result);
            countPalindrome(s, i, i+1, result);
        }
        return result;
    }
};