#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int find(vector<int>& root, int n) {
        if (root[n] < 0) return n; // 루트 노드의 루트 노드(부모)는 없으므로 음수로 설정(음수 절대값이 집합 크기)
        root[n] = find(root, root[n]); // 1(루트) <- 3 <- 7(리프) 이라면, find(7) == find(3) == find(1) == 1
        return root[n];
    }

    void union_f(vector<int>& root, int a, int b) {
        a = find(root, a);
        b = find(root, b);
        if (a == b) return; // 루트가 같으면 이미 같은 집합
        root[a] += root[b]; // 루트가 다르면 a의 루트에 다른 집합의 크기까지 포함하고,
        root[b] = a; // 한 집합으로 합쳐진 b의 루트는 a의 루트로 변경
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        vector<int> root(1001, -1), result;
        int node1, node2;
        for (int i = 0; i < edges.size(); i++) {
            node1 = edges[i][0];
            node2 = edges[i][1];
            if (find(root, node1) == find(root, node2)) result.insert(result.end(), edges[i].begin(), edges[i].end());
            else union_f(root, node1, node2);
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}