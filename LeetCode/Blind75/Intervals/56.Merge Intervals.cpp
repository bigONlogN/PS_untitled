#include <iostream>
using namespace std;

class Solution {
public:
    inline vector<vector<int>> merge(vector<vector<int>>& intervals) {
        vector<vector<int>> result;
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        result.push_back(intervals[0]);
        for (int i = 1; i < intervals.size(); i++) {
            vector<int>& prev = result.back(), & cur = intervals[i];
            if (prev[1] >= cur[0]) prev = { prev[0], max(prev[1], cur[1]) };
            else result.push_back(cur);
        }
        return result;
    }
};