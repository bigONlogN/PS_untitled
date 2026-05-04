#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    int findLongestChain(vector<vector<int>>& pairs) {
        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        int pre_e = INT_MIN, result = 0;
        for (const auto& cur : pairs)
            if (cur[0] > pre_e) {
                result++;
                pre_e = cur[1];
            }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
