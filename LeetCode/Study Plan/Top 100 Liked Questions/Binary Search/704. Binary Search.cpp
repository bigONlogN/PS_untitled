#include <iostream>
#include <queue>
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int l = 0, r = nums.size() - 1, m, cur;
        while (l < r) {
            m = (l + r) / 2;
            cur = nums[m];
            if (target < cur) { r = m - 1; }
            else if (target > cur) { l = m + 1; }
            else { return m; }
        }
        m = (l + r) / 2;
        cur = nums[m];
        return target == cur ? m : -1 ;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}