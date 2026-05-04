#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

class Solution {
public:
    struct TempIdx {
        int t, i;
    };

    inline vector<int> dailyTemperatures(vector<int>& temperatures) {
        stack<TempIdx> st;
        int t, t_size = temperatures.size();
        vector<int> result(t_size, 0);
        for (int i = t_size - 1; i >= 0; i--) {
            t = temperatures[i];
            while (!st.empty() && st.top().t <= t) st.pop();
            if (!st.empty()) result[i] = st.top().i - i;
            st.push({ t, i } );
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {

}