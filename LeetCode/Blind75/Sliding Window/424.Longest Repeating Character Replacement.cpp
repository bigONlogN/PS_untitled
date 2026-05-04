#include <iostream>
#include <algorithm>
using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        if (s.size() == 1) return 1;
        int wl = 0, wr = 0, max_freq = 0, count[26], result = 0;
        char c, max_c = s[0];

        while (wr < s.length()) {
            c = s[wr];
            count[c - 'A']++;

            if (count[c - 'A'] > count[max_c - 'A']) {
                max_freq = count[c - 'A'];
                max_c = c;
            } else max_freq = count[max_c - 'A']; // 기존 최대 문자가 최대빈도 유지일 때

            if (wr - wl + 1 - max_freq > k) {
                c = s[wl];
                count[c - 'A']--;
                wl++;
            }
            result = max(result, wr - wl + 1);
            wr++;
        }
        return result;
    }
};