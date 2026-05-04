class Solution {
public:
    int findMin(vector<int>& nums) {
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
            if (nums[e] < lowest_val_in_large) fresult = e;
            break;
        }
        return fresult == -1 ? nums[0] : nums[fresult];
    }
};