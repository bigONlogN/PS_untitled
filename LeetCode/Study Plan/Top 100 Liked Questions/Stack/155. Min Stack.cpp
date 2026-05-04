#include <algorithm>
#include <stack>

using namespace std;

class MinStack {
public:
    stack<int> st, min_st;

    MinStack() {
        min_st.push(INT_MAX);
    }

    void push(int val) {
        st.push(val);
        min_st.push(min(min_st.top(), val));
    }

    void pop() {
        min_st.pop();
        st.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return min_st.top();
    }
};

/**
 * Your MinStack object will be instantiated and called as such:
 * MinStack* obj = new MinStack();
 * obj->push(val);
 * obj->pop();
 * int param_3 = obj->top();
 * int param_4 = obj->getMin();
 */

int main(int argc, const char * argv[]) {
    Solution s;

}