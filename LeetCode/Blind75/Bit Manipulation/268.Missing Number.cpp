#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_set>
#include <bitset>
using namespace std;

inline int missingNumber(vector<int>& nums) {
    int size = nums.size();
    if (size == 1) nums[0];
    bitset<10001> bs;
    for (int i = 0; i < size; i++) bs.set(nums[i]);
    for (int i = 0; i <= size; i++)
        if (!bs[i]) return i;
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
