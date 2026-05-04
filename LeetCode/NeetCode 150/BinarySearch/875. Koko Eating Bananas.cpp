#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    inline bool canEatAll(const vector<int>& piles, int h, int ev) {
        if (ev == 0) return false;
        auto ub = upper_bound(piles.begin(), piles.end(), ev);
        int idx = ub - piles.begin();
        long long h_sum = idx;
        for (int i = idx; i < piles.size(); ++i)
            h_sum += (piles[i] / ev) + (piles[i] % ev ? 1 : 0);
        return h_sum <= h;
    }

    int minEatingSpeed(vector<int>& piles, int h) {
        sort(piles.begin(), piles.end());
        long long n = piles.size(), s = 1, e = piles.back(), m, result;
        while (s < e) {
            m = (s + e) / 2;
            if (canEatAll(piles, h, m)) {
                e = m - 1;
                if (e == 0) return m;
                result = m;
            } else s = m + 1;
        }
        m = (s + e) / 2;
        if (canEatAll(piles, h, m)) result = m;
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}