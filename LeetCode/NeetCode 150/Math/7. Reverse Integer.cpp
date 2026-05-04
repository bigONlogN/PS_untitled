#include <algorithm>
#include <vector>
#include <climits>
#include <cmath>

using namespace std;

class Solution {
public:
    inline int getDigitAndFill(long long x, vector<int>& r_nums) {
        int digit = 0;
        while (x != 0) {
            r_nums.push_back(x % 10);
            x /= 10;
            digit++;
        }
        return digit;
    }

    int reverse(int x) {
        if (-10 < x && x < 10) return x;
        vector<int> r_nums;
        bool isPositive = (x >= 0);
        int d;
        long long result = 0, nx = isPositive ? x : (long long)x * -1;
        d = getDigitAndFill(nx, r_nums);
        for (int i = d; i >= 1; i--)
            result += r_nums[d - i] * pow(10, i - 1);
        if (!isPositive) result = result * -1;
        if (result < INT_MIN || result > INT_MAX) return 0;
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}