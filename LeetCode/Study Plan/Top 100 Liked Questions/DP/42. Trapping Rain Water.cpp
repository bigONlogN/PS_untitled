#include <algorithm>
#include <stack>

using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size(), level, h, water = 0;
        vector<int> l_max(n, 0), r_max(n, 0);
        l_max[0] = height[0], r_max[n - 1] = height[n - 1];
        for (int i = 1; i < n; i++) {
            l_max[i] = max(l_max[i - 1], height[i]);
            r_max[n -1 -i] = max(r_max[n - i], height[n -1 -i]);
        }
        for (int i = 0; i < n; i++) {
            level = min(l_max[i], r_max[i]);
            h = height[i];
            if (level > h) water += level - h;
        }
        return water;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}