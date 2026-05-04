#include <iostream>
#include <algorithm>
#include <vector>
// #include <map>
#include <unordered_map>
#include <set>

using namespace std;

class Solution {
public:
    inline void backtrack(const vector<int>& nums, vector<vector<int>>& result, vector<int> temp, int idx) {
        if (idx == nums.size()) {
            result.push_back(temp);
            return;
        }

        temp.push_back(nums[idx]);
        backtrack(nums, result, temp, idx + 1);
        temp.pop_back();

        while (idx + 1 < nums.size() && nums[idx] == nums[idx+1]) idx++;
        backtrack(nums, result, temp, idx + 1);
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> temp;
        sort(nums.begin(), nums.end());
        backtrack(nums, result, temp, 0);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}