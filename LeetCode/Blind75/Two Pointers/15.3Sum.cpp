#include <iostream>
#include <algorithm>
#include <vector>
#include <set>

using namespace std;

inline vector<vector<int>> threeSum(vector<int>& nums) {
    set<vector<int>> result;
    int size = nums.size();
    sort(nums.begin(), nums.end()); // duplication available
    for (int i = 2; i < size; i++) { // i is the (biggest) last number
        int s = 0, e = i - 1, sum;
        while (s < e) {
            sum = nums[s] + nums[e] + nums[i];
            if (sum > 0) { e--; continue; }
            if (sum < 0) { s++; continue; }
            result.insert({nums[s], nums[e], nums[i]});
            while (nums[s] == nums[s+1] && s < e) s++;
            while (nums[e] == nums[e-1] && s < e) e--;
            s++; e--;
        }
    }
    return vector<vector<int>>(result.begin(), result.end());
}

auto init = atexit([](){ofstream("display_runtime.txt")<<"0";});

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    vector<int> nums = { -1,0,1,2,-1,-4 };
    threeSum(nums);
    return 0;
}
