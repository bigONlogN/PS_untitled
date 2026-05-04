#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size(), cp_n = n, idx;
        vector<int> result;
        result.reserve(n);
        k %= n;
        if (!k) return;
        idx = n - k;
        while (n--) {
            result.push_back(nums[idx++]);
            if (idx == cp_n) idx = 0;
        }
        nums = result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
}