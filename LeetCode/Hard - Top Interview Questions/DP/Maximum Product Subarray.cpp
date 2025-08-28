class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int size = nums.size(), max_v = nums[0], min_v = nums[0], num = 0;
        int pre_max = nums[0], pre_min = nums[0], result = nums[0];
        
        for (int i=1; i<size; i++) {
            num = nums[i];
            
            pre_max = max_v; 
            pre_min = min_v;
            
            max_v = max(num, max(pre_max * num, pre_min * num));
            min_v = min(num, min(pre_max * num, pre_min * num));
            result = max(result, max_v);
        }
        
        return result;
    }
};