#include <iostream>
#include <unordered_map>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size(), sum = 0, result = 0;
        unordered_map<int, int> sumToCnt;
        sumToCnt[0] = 1;
        for (int i = 0; i < n; i++) {
            sum += nums[i];
            if (sumToCnt.count(sum - k)) result += sumToCnt[sum - k];
            ++sumToCnt[sum];
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {

}