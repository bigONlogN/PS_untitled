#include <vector>
using namespace std;

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        long long product_not_zero = 1;
        int num_zero = 0, zero_idx, size = nums.size(); // 2개 이상이면 모두 0, 1개면 해당 인덱스 제외한 값만 0아님
        for (int i = 0; i < size; i++) {
            if (nums[i]) product_not_zero *= nums[i];
            else {
                num_zero++;
                zero_idx = i;
            }
        }

        if (num_zero > 1) { return vector<int>(size, 0); }
        else if (num_zero == 1) {
            vector<int> result(size, 0);
            result[zero_idx] = product_not_zero;
            return result;
        } else {
            for (int i = 0; i < size; i++) nums[i] = product_not_zero / nums[i];
            return nums;
        }
    }
};