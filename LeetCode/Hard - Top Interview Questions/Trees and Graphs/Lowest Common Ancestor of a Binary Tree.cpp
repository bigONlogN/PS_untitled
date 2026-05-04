#include <iostream>
#include <string>
#include <algorithm>
#include <queue>
#include <map>
using namespace std;

#define MAX_NODES 100000
#define MAX_DEPTH 17 // int_log2(MAX_NODES) + 1

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

struct QNode {
    TreeNode *node;
    int idx;
};

int ancestor[MAX_NODES+1][MAX_DEPTH+1];
int depth[MAX_NODES+1], maxIdx = 1, pi, qi;

void treeToArrAndDepth(TreeNode* root, int pv, int qv, int idx, int d, TreeNode* treeArr[]) {
    queue<QNode> q;
    q.push(QNode{ root, idx });
    int qsize;

    while (!q.empty()) {
        qsize = q.size();
        d++;
        for (int i = 0; i < qsize; i++) {
            QNode qcur = q.front(); q.pop();
            TreeNode* cur = qcur.node;
            idx = qcur.idx;
            if (cur->val == pv) pi = idx;
            if (cur->val == qv) qi = idx;
            treeArr[idx] = cur;
            depth[idx] = d;
            if (cur->left) {
                ancestor[++maxIdx][0] = idx;
                q.push({cur->left, maxIdx});
            }
            if (cur->right) {
                ancestor[++maxIdx][0] = idx;
                q.push({cur->right, maxIdx});
            }
        }
    }
}

void makeAncestor() {
    for (int pow = 1; pow <= MAX_DEPTH; pow++)
        for (int i = 1; i <= maxIdx; i++)
            if (ancestor[i][pow-1])
                ancestor[i][pow] = ancestor[ancestor[i][pow-1]][pow-1];
}

int lca(int d, int s) { // deep, shallow
    // 두 노드 깊이 차 없애기
    for (int pow = MAX_DEPTH; pow >= 0; pow--)
        if (depth[d] - depth[s] >= (1 << pow)) d = ancestor[d][pow];

    // 공통 조상 찾기
    for (int pow = MAX_DEPTH; pow >= 0; pow--) {
        if (ancestor[d][pow] != 0 && ancestor[d][pow] != ancestor[s][pow]) {
            d = ancestor[d][pow];
            s = ancestor[s][pow];
        }
        if (d == s) { return s; } // 깊이 차 없애면서, 깊은 노드의 조상이 s인 경우
        if (ancestor[d][0] == ancestor[s][0]) { return ancestor[d][0]; } // 공통 조상 찾은 경우
    }
    return 0;
}

TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    TreeNode* treeArr[MAX_NODES+1];
    treeToArrAndDepth(root, p->val, q->val,1, 0, treeArr); // root 의 idx = 1, depth = 1
    makeAncestor();
    if (pi < qi) swap(pi, qi);
    return treeArr[lca(pi, qi)];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
