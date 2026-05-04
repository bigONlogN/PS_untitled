#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    struct NODE {
        int d, w = 0;
    };

    struct QNODE {
        int node, t_sum;
    };

    inline void bfs_dijk(int k, const vector<vector<NODE>>& edge, vector<int>& delay) {
        queue<QNODE> q;
        q.push(QNODE{k, 0});
        int neighbor, w, t_sum;
        vector<NODE> edges;
        while (!q.empty()) {
            QNODE cur = q.front(); q.pop();
            edges = edge[cur.node];
            for (const auto& node : edges) {
                neighbor = node.d;
                w = node.w;
                t_sum = cur.t_sum + w;
                if (delay[neighbor] <= t_sum) continue;
                delay[neighbor] = t_sum;
                q.push(QNODE{neighbor, t_sum});
            }
        }
    }

    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<NODE>> edge(n + 1);
        int en = times.size(), cur_d, result = 0;
        vector<int> temp, delay(n + 1, INT_MAX);
        delay[k] = 0;
        for (int i = 0; i < en; i++) {
            temp = times[i];
            edge[temp[0]].push_back({temp[1], temp[2]});
        }
        bfs_dijk(k, edge, delay);
        for (int i = 1; i <= n; i++) {
            cur_d = delay[i];
            if (cur_d == INT_MAX) return -1;
            result = max(result, cur_d);
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}