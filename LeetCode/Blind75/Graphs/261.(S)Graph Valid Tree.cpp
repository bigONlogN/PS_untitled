// https://neetcode.io/problems/valid-tree?list=blind75
#include <iostream>
#include <unordered_set>
#include <climits>
using namespace std;

class Solution {
public:
    inline int find(vector<int>& root, int n) {
        if (root[n] < 0) return n; // 루트 노드의 루트 노드(부모)는 없으므로 음수로 설정(음수 절대값이 집합 크기)
        root[n] = find(root, root[n]); // 1(루트) <- 3 <- 7(리프) 이라면, find(7) == find(3) == find(1) == 1
        return root[n];
    }

    bool validTree(int n, vector<vector<int>>& edges) {
        vector<int> root(n, -1);
        int rootA, rootB;

        for (auto edge: edges) {
            rootA = find(root, edge[0]);
            rootB = find(root, edge[1]);
            if (rootA == rootB) return false;
            root[rootA] += root[rootB];
            root[rootB] = rootA;
            n--;
        }
        return n == 1;
    }
};


int main() {
    return 0;
}