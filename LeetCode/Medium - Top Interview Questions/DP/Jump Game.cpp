#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool canJump(vector<int>& nums) {
    bool fromZero[10001] = { true, false, };
    int size = nums.size();
    for (int main = 0; main < size; main++) {
        if (!fromZero[main]) continue;
        for (int j = main + nums[main]; j > main; j--)
            if (j < size) fromZero[j] = true;
    }
    return fromZero[size -1];
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
