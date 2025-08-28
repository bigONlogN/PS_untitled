#include <iostream>
#include <string>
using namespace std;

void backtrack(const vector<int>& nums, vector<bool>& visited, vector<vector<int>>& result, vector<int>& temp, int t_idx) {
    if (t_idx == nums.size()) {
        result.push_back(temp);
        return;
    }

    for (int i = 0; i < nums.size(); i++) {
        if (visited[i]) continue;
        temp[t_idx] = nums[i];
        visited[i] = true;
        backtrack(nums, visited, result, temp, t_idx + 1);
        visited[i] = false;
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> result;
    vector<bool> visited(nums.size(), false);
    vector<int> temp(nums.size(), -11);
    backtrack(nums, visited, result, temp, 0);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    vector<int> nums = {0, 1};
    vector<vector<int>> rst = permute(nums);
    for (int i = 0; i < rst.size(); i++) {
        cout << '[';
        for (int j = 0; j < rst[i].size(); j++) {
            cout << rst[i][j] << ", ";
        }
        cout << ']' << endl;
    }
    return 0;
}
