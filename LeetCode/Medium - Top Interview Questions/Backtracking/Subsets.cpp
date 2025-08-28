#include <iostream>
#include <string>
#include <set>
using namespace std;

void subset_back(const vector<int>& nums, vector<vector<int>>& result, vector<int>& temp, int idx) {
    result.push_back(temp);
    for (int i=idx; i < nums.size(); i++) {
        temp.push_back(nums[i]);
        subset_back(nums, result, temp, i + 1);
        temp.pop_back();
    }
}

vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> temp;
    subset_back(nums, result, temp, 0);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    vector<int> nums = { 1, 2, 3 };
    vector<vector<int>> result = subsets(nums);

    for (int i = 0; i < result.size(); i++) {
        cout << '[';
        for (int j = 0; j < result[i].size(); j++)
            cout << result[i][j] << (j == result[i].size() - 1 ? "" : ",");
        cout << ']';
    }
    return 0;
}
