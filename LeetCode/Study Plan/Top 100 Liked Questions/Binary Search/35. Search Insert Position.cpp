#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        auto it = upper_bound(nums.begin(), nums.end(), target);
        int idx = it - nums.begin();
        if (idx - 1 >= 0 && nums[idx -1] == target) return idx - 1;
        return idx;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}