#include <iostream>
#include <algorithm>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    void backtrack(vector<int>& candidates, int target, vector<vector<int>>& result, vector<int>& comb, int idx, int sum) {
        if (idx > candidates.size() || sum >= target) {
            if (sum == target) result.push_back(comb);
            return;
        }
        int cur;
        for (int i = idx; i < candidates.size(); i++) {
            if (i > idx && candidates[i] == candidates[i-1]) continue; // prevent same value at a point(same depth)
            cur = candidates[i];
            comb.push_back(cur);
            backtrack(candidates, target, result, comb, i + 1, sum + cur);
            comb.pop_back();
        }
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        int n = candidates.size(), cur, cand_sum = 0;
        vector<int> comb, newCandates;
        sort(candidates.begin(), candidates.end());
        unordered_map<int, int> valToNum;
        for (int i = 0; i < n; i++) {
            cur = candidates[i];
            valToNum[cur]++;
        }
        for (auto it : valToNum) {
            int val = it.first, num = it.second;
            num = min(num, target/val);
            while (num--) {
                newCandates.push_back(val);
                cand_sum += val;
            }
        }
        if (cand_sum != target) backtrack(newCandates, target, result, comb, 0, 0);
        else result.push_back(newCandates);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}