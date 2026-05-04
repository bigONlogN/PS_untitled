#include <algorithm>
#include <vector>
#include <stack>
#include <cmath>

using namespace std;

class Solution {
public:
    bool checkValidString(string s) {
        int n = s.size();
        char cur;
        stack<int> oi_st, wi_st; // open index stack, wild card index stack
        for (int i = 0; i < n; i++) {
            cur = s[i];
            if (cur == '(') {
                oi_st.push(i); continue;
            }
            if (cur == '*') {
                wi_st.push(i); continue;
            }
            if (!oi_st.empty()) oi_st.pop();
            else if (!wi_st.empty()) wi_st.pop();
            else return false;
        }
        while (!oi_st.empty() && !wi_st.empty()) {
            if (oi_st.top() < wi_st.top()) {
                oi_st.pop();
                wi_st.pop();
            } else return false;
        }
        return oi_st.empty();
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}