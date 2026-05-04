#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <bitset>

using namespace std;

inline vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
    vector<vector<int>> result;
    vector<int> last, merged;
    if (intervals.empty()) {
        result.push_back(newInterval);
        return result;
    }
    // insert newInterval
    for (int i = 0; i < intervals.size(); i++)
        if (intervals[i][0] > newInterval[0]) {
            intervals.insert(intervals.begin() + i, newInterval);
            newInterval.clear(); break;
        }
    if (!newInterval.empty()) intervals.push_back(newInterval);

    // merge all
    result.push_back(intervals[0]);
    for (int i = 1; i < intervals.size(); i++) {
        last = result.back();
        if (last[1] < intervals[i][0]) result.push_back(intervals[i]); // not overlap
        else { // overlap
            result.pop_back();
            merged = { last[0], max(last[1], intervals[i][1]) };
            result.push_back(merged);
        }
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
