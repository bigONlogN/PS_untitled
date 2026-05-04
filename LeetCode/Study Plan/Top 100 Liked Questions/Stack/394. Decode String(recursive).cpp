#include <iostream>
#include <stack>
#include <map>
using namespace std;

class Solution {
public:
    int ten_pow(int n) {
        int result = 1;
        for (int i = 0; i < n; i++) result *= 10;
        return result;
    }

    string decode(map<int, int>& bracket_idxes, const string& s, int s_i, int e_i) {
        if (s_i > e_i) return "";
        string result = "", cur = "";
        int first_open = -1, close, idx, digit_start, repeat = 0;

        // find first open bracket and corresponding close bracket index
        for (auto idxs: bracket_idxes)
            if (s_i <= idxs.first && idxs.first <= e_i) { first_open = idxs.first; break; }
        if (first_open == -1) return s.substr(s_i, e_i - s_i + 1);
        close = bracket_idxes[first_open];

        // find repeat number before first open bracket
        idx = first_open - 1;
        while (s_i <= idx && '0' <= s[idx] && s[idx] <= '9') {
            digit_start = idx;
            int num = s[idx] - '0';
            repeat += num * ten_pow(first_open - 1 - idx);
            idx--;
        }

        // ** assemble string
        // substring before first bracket digit, has no bracket. so just apply substr (no recursive function)
        if (s_i < digit_start) result += s.substr(s_i, digit_start - s_i);
        // first bracket substring. multiply repeat number for inner substring(inner substring can have bracket, so apply recursive function)
        cur = decode(bracket_idxes, s, first_open + 1, close - 1);
        for (int i = 0; i < repeat; i++) result += cur;
        // next substring of first bracket substring. this substring also can have bracket, so apply recursive function
        if (close < e_i) result += decode(bracket_idxes, s, close + 1, e_i);
        return result;
    }

    string decodeString(string s) {
        map<int, int> bracket_idxes;
        stack<int> st; // open bracket idx
        int open_i;
        for (int i = 0; i < s.length(); i++) {
            if (s[i] == '[') {
                st.push(i);
                continue;
            }
            if (s[i] == ']') {
                open_i = st.top(); st.pop();
                bracket_idxes[open_i] = i;
            }
        }
        return decode(bracket_idxes, s, 0, s.length() - 1);
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
    cout << s.decodeString("2[abc]3[cd]ef");
}