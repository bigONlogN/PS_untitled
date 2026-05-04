#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n = nums.size(), hn = n / 2, cur;
        unordered_map<int, int> num_to_freq;
        for (int i = 0; i < n; i++) {
            cur = nums[i];
            num_to_freq[cur]++;
            if (num_to_freq[cur] > hn) return cur;
        }
        return -1;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}