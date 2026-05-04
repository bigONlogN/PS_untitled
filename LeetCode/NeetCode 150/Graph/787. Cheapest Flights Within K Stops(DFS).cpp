#include <algorithm>
#include <vector>
#include <stack>
#include <cmath>
#include <bitset>

using namespace std;

class Solution {
public:
    struct DEST {
        int dst, price;
    };

    vector<vector<int>> dp; // dp[depth][cur] = minimum price_sum (until this cur with depth)

    inline void dfs(const vector<vector<DEST>>& f, int cur, const int dst, int& result, const int k, int depth, int price_sum, bitset<100> vst) {
        if (depth > k || result <= price_sum || dp[depth][cur] <= price_sum) return;
        if (cur == dst) {
            result = min(result, price_sum);
            return;
        }
        DEST nn;
        vst.set(cur);
        dp[depth][cur] = min(dp[depth][cur], price_sum);

        for (int i = 0; i < f[cur].size(); i++) {
            nn = f[cur][i];
            if (!vst[nn.dst])
                dfs(f, nn.dst, dst, result, k, depth + 1, price_sum + nn.price, vst);
        }
    }

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<DEST>> f(n); // f[src] = { {dst1, price1}, {dst1, price1}, ... }
        dp.assign(k + 2, vector<int>(n, INT_MAX));
        int result = INT_MAX;
        bitset<100> vst;
        for (int i = 0; i < flights.size(); i++)
            f[flights[i][0]].push_back(DEST{flights[i][1], flights[i][2]});
        dfs(f, src, dst, result, k + 1, 0, 0, vst);
        return result == INT_MAX ? -1 : result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}