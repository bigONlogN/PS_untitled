#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

void backtrack(vector<vector<int>>& result, vector<int>& comb, vector<int>& candidates, int target, int sum, int idx) {
    if (sum >= target) {
        if (sum == target) result.push_back(comb);
        return;
    }
    for (int i = idx; i < candidates.size(); i++) {
        int num = candidates[i];
        comb.push_back(num);
        backtrack(result, comb, candidates, target, sum + num, i);
        comb.pop_back();
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    vector<vector<int>> result;
    vector<int> comb;
    backtrack(result, comb, candidates, target, 0, 0);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
