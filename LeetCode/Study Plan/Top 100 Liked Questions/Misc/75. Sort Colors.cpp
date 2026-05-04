#include <iostream>
using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int r = 0, w = 0, b = 0;
        for (int num: nums) {
            if (num == 0) r++;
            else if (num == 1) w++;
            else if (num == 2) b++;
        }
        vector<int> result(r + w + b, 0);
        for (int i = r; i < r + w; i++) result[i] = 1;
        for (int i = r + w; i < r + w + b; i++) result[i] = 2;
        nums = result;
    }
};

int main(int argc, const char * argv[]) {

}