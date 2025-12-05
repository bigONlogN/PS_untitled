#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    bool isNStraightHand(vector<int>& hand, int groupSize) {
        unordered_map<int, int> num_to_count;
        int n = hand.size();
        sort(hand.begin(), hand.end());
        for (int i = 0; i < n; i++) num_to_count[hand[i]]++;

        for (const int& num : hand) {
            if (!num_to_count[num]) continue;
            for (int i = num; i < num + groupSize; i++) {
                if (!num_to_count[i]) return false;
                num_to_count[i]--;
            }
        }
        return true;
    }
};

int main(int argc, const char *argv[]) {
    Solution s;
}
