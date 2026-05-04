// https://neetcode.io/problems/count-connected-components?list=blind75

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

    inline void union_f(vector<int>& root, int a, int b) {
        a = find(root, a);
        b = find(root, b);
        if (a == b) return; // 루트가 같으면 이미 같은 집합
        if (a < b) swap(a, b);
        root[a] += root[b]; // 루트가 다르면 a의 루트에 다른 집합의 크기까지 포함하고,
        root[b] = a; // 한 집합으로 합쳐진 b의 루트는 a의 루트로 변경
    }

    inline int countComponents(int n, vector<vector<int>>& edges) {
        int result = 0;
        vector<int> root(n, -1);
        for (auto edge : edges)
            union_f(root, edge[0], edge[1]);
        for (int i = 0; i < n; i++)
            if (root[i] < 0) result++;
        return result;
    }
};


int main() {
    return 0;
}