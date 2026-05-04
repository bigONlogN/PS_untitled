#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    inline double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int i1 = 0, i2 = 0, n, hn, n1 = nums1.size(), n2 = nums2.size();
        vector<int> new_nums;
        new_nums.reserve(n1 + n2 + 1);
        while (i1 < nums1.size() && i2 < nums2.size()) {
            if (nums1[i1] <= nums2[i2]) new_nums.push_back(nums1[i1++]);
            else new_nums.push_back(nums2[i2++]);
        }
        while (i1 < nums1.size()) new_nums.push_back(nums1[i1++]);
        while (i2 < nums2.size()) new_nums.push_back(nums2[i2++]);
        n = new_nums.size();
        hn = n / 2;
        return n % 2 ? new_nums[hn] : (new_nums[hn - 1] + new_nums[hn]) / 2.0;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}