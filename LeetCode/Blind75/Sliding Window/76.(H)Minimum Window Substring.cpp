#include <iostream>
#include <unordered_map>
#include <climits>
using namespace std;

// cout << (int)'A' << '\n'; // 65
// cout << (int)'Z' << '\n'; // 90
// cout << (int)'a' << '\n'; // 97
// cout << (int)'z' << '\n'; // 122

struct Substring {
    int pos, len = INT_MAX;
};

inline bool containT(const unordered_map<char, int>& t_freq) {
    int fresult = 0;
    for (const auto &tc: t_freq)
        if (tc.second > 0)
        fresult += tc.second;
    return !fresult;
}

class Solution {
public:
    inline string minWindow(string& s, string& t) {
        // string result;
        Substring ss;
        int m = s.size(), j = 0, sublen;
        unordered_map<char, int> t_freq;
        for (const auto& tc: t) t_freq[tc]++;

        for (int i = 0; i < m; i++) { // extend
            char r_c = s[i];
            if (t_freq.count(r_c)) t_freq[r_c]--;
            // contract
            while (j <= i && containT(t_freq)) {
                sublen = i - j + 1;
                if (ss.len == INT_MAX || ss.len >= sublen) ss = { j, sublen }; // result = s.substr(j, i - j + 1);
                char l_c = s[j++];
                if (t_freq.count(l_c)) t_freq[l_c]++;
            }
        }
        return ss.len == INT_MAX ? "" : s.substr(ss.pos, ss.len);
    }
};

int main() {
    return 0;
}