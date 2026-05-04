#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_map>

using namespace std;

vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> vtoi;
    int pair;
    for (int i = 0; i < nums.size(); i++) {
        pair = target - nums[i];
        if (vtoi.find(pair) != vtoi.end()) return { vtoi[pair], i };
        vtoi[nums[i]] = i;
    }
    return {};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
