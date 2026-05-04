#include <iostream>

using namespace std;

class Solution {
public:
    int freq[26];
    // all 0 is true(window contains all charaters)
    bool containsAll() {
        for (int i = 0; i < 26; i++)
            if (freq[i] != 0) return false;
        return true;
    }

    bool checkInclusion(string s1, string s2) {
        int l = 0, window = s1.length();
        char cur;
        for (int i = 0; i < window; i++) freq[s1[i] - 'a']++;
        for (int r = 0; r < s2.length(); r++) {
            cur = s2[r];
            freq[cur - 'a']--;
            while (r - l + 1 > window) {
                cur = s2[l++];
                freq[cur - 'a']++;
            }
            if (containsAll()) return true;
        }
        // never contains all s1 characters
        return false;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}