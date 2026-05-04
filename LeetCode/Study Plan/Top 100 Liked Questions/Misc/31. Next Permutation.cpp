#include <iostream>
#include <algorithm>

using namespace std;

class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        next_permutation(nums.begin(), nums.end());
        return;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}