#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <stack>
using namespace std;

class Solution {
public:
    inline vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<short, short> v_to_i;
        stack<short> st;
        short cur_v;
        for (int i = nums2.size() - 1; i >= 0; i--) {
            cur_v = nums2[i];
            v_to_i[cur_v] = i;
            while (!st.empty() && st.top() <= cur_v) st.pop();
            nums2[i] = st.empty() ? -1 : st.top();
            st.push(cur_v);
        }
        for (int i = 0; i < nums1.size(); i++)
            nums1[i] = nums2[v_to_i[nums1[i]]];
        return nums1;
    }
};
