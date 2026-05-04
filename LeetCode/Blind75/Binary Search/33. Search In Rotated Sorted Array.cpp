#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>

using namespace std;

int lowest_i_in_small(const vector<int>& nums) {
    int lowest_val_in_large = nums[0], s = 0, e = nums.size() - 1, m, fresult = -1;
    while (s <= e) {
        cout << "s: " << s << ", e: " << e << '\n';
        m = (s + e) / 2; // m == 0
        if (nums[m] > lowest_val_in_large) { s = m + 1; continue; }
        if (nums[m] < lowest_val_in_large) {
            fresult = m;
            e = m - 1;
            continue;
        }
        if (nums[m] < lowest_val_in_large) fresult = m;
        break;
    }
    return fresult;
}

int b_search_idx(const vector<int>& nums, int target, int s, int e) {
    int m;
    while (s <= e) {
        m = (s + e) / 2;
        if (nums[m] > target) { e = m - 1; continue; }
        if (nums[m] < target) { s = m + 1; continue; }
        return m;
    }
    return -1;
}

int search(vector<int>& nums, int target) {
    int idx = lowest_i_in_small(nums), nsize = nums.size(), result;
    cout << "idx: " << idx << '\n';
    if (idx == -1) result = b_search_idx(nums, target, 0, nsize - 1);
    else {
        if (target < nums[0]) result = b_search_idx(nums, target, idx, nsize - 1);
        else result = b_search_idx(nums, target, 0, idx - 1);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    vector<int> nums = { 5, 1, 2, 3, 4 };  // { 5, 1 ,3 };  // { 3, 5, 1 }; // { 3, 1 }; // { 1, 3 }; // { 4,5,6,7,0,1,2 };
    int result = search(nums, 1);
    cout << "result: " << result << '\n';
    return 0;
}
