#include <iostream>
#include <algorithm>
#include <vector>
#include <unordered_set>
#include <unordered_map>
using namespace std;

class Solution {
public:
    inline int totalFruit(vector<int>& fruits) {
        int result = 0, j = 0, cur, prev;
        unordered_map<int, int> type_nums;
        for (int i = 0; i < fruits.size(); i++) {
            cur = fruits[i];
            type_nums[cur]++;
            while (type_nums.size() > 2) {
                prev = fruits[j++];
                if (--type_nums[prev] == 0) type_nums.erase(prev);
            }
            result = max(result, i - j + 1);
        }
        return result;
    }
};