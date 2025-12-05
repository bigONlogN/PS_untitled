#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> result;
        int n = s.size(), si = 0, ei = 0, mi = -1;
        char ch;
        unordered_map<char, int> last_idx;
        for (int i = 0; i < 26; i++) last_idx[(char)('a' + i)] = -1;
        for (int i = n - 1; i >= 0; i--) {
            ch = s[i];
            if (last_idx[ch] == -1) last_idx[ch] = i;
        }

        while (si <= ei && ei < n) {
            while (mi < ei) {
                ch = s[ei];
                ei = last_idx[ch];

                ch = s[++mi];
                if (ei < last_idx[ch]) ei = last_idx[ch];
            }
            result.push_back(ei - si + 1);
            mi = ei++;
            si = ei;
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}