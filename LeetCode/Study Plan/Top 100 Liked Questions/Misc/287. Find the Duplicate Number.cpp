#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        vector<bool> dup(100001, false);
        for (int num : nums) {
            dup[num] = dup[num] ? false : true;
            if (!dup[num]) return num;
        }
        return -1;
    }
};

int main(int argc, const char * argv[]) {

}