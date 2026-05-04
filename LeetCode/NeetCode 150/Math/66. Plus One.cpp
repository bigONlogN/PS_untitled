#include <algorithm>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        vector<int> result;
        int n = digits.size(), sum = 1, carry = 0;
        sum += digits[n - 1];
        if (sum == 10) { carry = 1; sum %= 10; }
        result.push_back(sum);
        if (n == 1 && carry) result.push_back(1);

        for (int i = n - 2; i >= 0; i--) {
            sum = digits[i] + carry;
            if (sum == 10) { carry = 1; sum %= 10; }
            else { carry = 0; }
            result.push_back(sum);
            if (i == 0 && carry) result.push_back(1);
        }
        reverse(result.begin(), result.end());
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}