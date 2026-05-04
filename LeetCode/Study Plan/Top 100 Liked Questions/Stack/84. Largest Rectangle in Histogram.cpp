#include <algorithm>
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size(), maxArea, width;
        vector<int> l_first_sm_i(n, -1), r_first_sm_i(n, n);
        stack<int> mono_dec_i_st; // top() is max, and descending order stack

        for (int i = 0; i < n; i++) {
            while (!mono_dec_i_st.empty() && heights[i] < heights[mono_dec_i_st.top()]) {
                r_first_sm_i[mono_dec_i_st.top()] = i;
                mono_dec_i_st.pop();
            }
            if (!mono_dec_i_st.empty()) l_first_sm_i[i] = mono_dec_i_st.top();
            mono_dec_i_st.push(i);
        }
        for (int i = 0; i < n; i++) {
            width = r_first_sm_i[i] - l_first_sm_i[i] - 1;
            maxArea = max(maxArea, width * heights[i]);
        }
        return maxArea;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}