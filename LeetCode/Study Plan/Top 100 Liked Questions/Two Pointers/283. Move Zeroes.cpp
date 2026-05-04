#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        queue<int> q;
        vector<int> result;
        int cur, num_zero = 0;

        for (int i = 0; i < nums.size(); i++) {
            cur = nums[i];
            if (cur) q.push(cur);
            else num_zero++;
        }
        while (!q.empty()) {
            result.push_back(q.front());
            q.pop();
        }
        for (int i = 0; i < num_zero; i++) result.push_back(0);
        nums = result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}