#include <iostream>
#include <stack>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        vector<int> result = { -1, -1 };
        int n = nums.size();
        if (nums.empty()) return result;
        auto ub = upper_bound(nums.begin(), nums.end(), target);
        auto lb = lower_bound(nums.begin(), nums.end(), target);
        int ub_i = ub - nums.begin() - 1, lb_i = lb - nums.begin();
        if (ub_i > -1 && ub_i < n && nums[ub_i] == target) result[1] = ub_i;
        if (lb_i > -1 && lb_i < n && nums[lb_i] == target) result[0] = lb_i;
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}