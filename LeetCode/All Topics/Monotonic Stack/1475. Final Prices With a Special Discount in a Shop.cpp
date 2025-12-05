#include <iostream>
#include <stack>
using namespace std;

class Solution {
public:
    inline vector<int> finalPrices(vector<int>& prices) {
        stack<short> st;
        short cur_v;
        // 다음(오른쪽), 작거나 같은값 탐색 ===> 역순, 증가스택(top 이 최대값)
        for (int i = prices.size() - 1; i >= 0; i--) {
            cur_v = prices[i];
            while (!st.empty() && st.top() > cur_v) st.pop(); // 이후 값이 현재 값보다 작거나 같아야 디스카운트되므로 현재값보다 큰 값은 모두 제거
            if (!st.empty()) prices[i] -= st.top();
            st.push(cur_v);
        }
        return prices;
    }
};