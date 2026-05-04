#include <vector>
using namespace std;

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        int duplicates = 0;
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        vector<int>& prev = intervals[0];
        for (int i = 1; i < intervals.size(); i++) {
            vector<int>& cur = intervals[i];
            if (prev[1] > cur[0]) { duplicates++; continue; }
            prev = cur;
        }
        return duplicates;
    }
};