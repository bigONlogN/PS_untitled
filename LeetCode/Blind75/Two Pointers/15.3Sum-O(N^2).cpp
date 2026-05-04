#include <iostream>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>

using namespace std;

void makeTwoSum(const vector<int>& nums, unordered_map<int, vector<vector<int>>>& twoSum) {
    int size = nums.size();
    for (int li = 0; li < size; li++)
        for (int hi = li + 1; hi < size; hi++)
            twoSum[ nums[li] + nums[hi] ].push_back({ li, hi });
}

vector<vector<int>> threeSum(vector<int>& nums) {
    int size = nums.size(), cur, li, hi;
    unordered_map<int, vector<vector<int>>> twoSum;
    unordered_set<vector<int>> sets;
    makeTwoSum(nums, twoSum);
    for (int i = 0; i < size; i++) {
        cur = nums[i];
        if (!twoSum.count(-cur)) continue;
        vector<vector<int>> curTwoSum = twoSum[-cur];
        for (auto twovec : curTwoSum) {
            li = twovec[0], hi = twovec[1];
            if (i == li || i == hi) continue;
            vector<int> v = { cur, nums[li], nums[hi] };
            sort(v.begin(), v.end());
            sets.insert(v);
        }
    }
    return vector<vector<int>>(sets.begin(), sets.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    vector<int> nums = { -1,0,1,2,-1,-4 };
    threeSum(nums);
    return 0;
}
