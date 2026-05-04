#include <iostream>
using namespace std;

class Solution {
public:
    inline vector<int> findAnagrams(string s, string p) {
        int sl = s.length(), pl = p.length(), r = 0, l = 0;
        vector<int> ana(26, 0), t_ana(26, 0), result;
        for (int i = 0; i < pl; i++) ana[p[i] - 'a']++;

        while (r < sl) {
            t_ana[s[r] - 'a']++;
            while (l < r && r - l >= pl) t_ana[s[l++] - 'a']--;
            if (r - l == pl - 1) { // check anagram
                for (int i = 0; i < 26; i++) {
                    if (ana[i] != t_ana[i]) break;
                    if (i == 25) result.push_back(l);
                }
            }
            r++;
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}