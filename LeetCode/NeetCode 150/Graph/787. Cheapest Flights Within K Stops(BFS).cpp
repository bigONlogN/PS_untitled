#include <algorithm>
#include <vector>
#include <queue>
#include <bitset>

using namespace std;

class Solution {
public:
    struct DEST {
        int dst, price;
    };

    struct QDEST {
        int node, price_sum;
    };

    vector<vector<int>> dp; // dp[depth][cur] = minimum price_sum (until this cur with depth)
    vector<int> b_dp; // b_dp[cur] = minimum price_sum (until this cur)

    inline void dfs(const vector<vector<DEST>>& edge, int cur, const int dst, int& result, const int k, int depth, int price_sum, bitset<100> vst) {
        if (depth > k || result <= price_sum || dp[depth][cur] <= price_sum) return;
        if (cur == dst) {
            result = min(result, price_sum);
            return;
        }
        vst.set(cur);
        DEST neighbor;
        dp[depth][cur] = min(dp[depth][cur], price_sum);

        for (int i = 0; i < edge[cur].size(); i++) {
            neighbor = edge[cur][i];
            if (!vst[neighbor.dst])
                dfs(edge, neighbor.dst, dst, result, k, depth + 1, price_sum + neighbor.price, vst);
        }
    }

    inline void bfs(const vector<vector<DEST>>& edge, const int dst, const int k, const int n, int src, int& result) {
        b_dp.assign(n, INT_MAX);
        queue<QDEST> q;
        q.push({src, 0});
        int qsize, rank = -1, cur_node, cur_price_sum;
        QDEST cur;
        DEST neighbor;

        while (!q.empty()) {
            qsize = q.size();
            if (++rank > k) return;
            for (int i = 0; i < qsize; i++) {
                cur = q.front(); q.pop();
                cur_node = cur.node; cur_price_sum = cur.price_sum;

                if (b_dp[cur_node] <= cur_price_sum) continue;
                b_dp[cur_node] = cur_price_sum;
                if (cur_node == dst) { result = min(result, cur_price_sum); continue; }

                for (int i = 0; i < edge[cur_node].size(); i++) {
                    neighbor = edge[cur_node][i];
                    q.push({neighbor.dst, cur_price_sum + neighbor.price});
                }
            }
        }
    }

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<DEST>> edge(n); // edge[src] = { {dst1, price1}, {dst1, price1}, ... }
        int result = INT_MAX;
        for (int i = 0; i < flights.size(); i++)
            edge[flights[i][0]].push_back(DEST{flights[i][1], flights[i][2]});
        // bitset<100> vst;
        // dp.assign(k + 2, vector<int>(n, INT_MAX));
        // dfs(f, src, dst, result, k + 1, 0, 0, vst);
        bfs(edge, dst, k + 1, n, src, result);
        return result == INT_MAX ? -1 : result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}