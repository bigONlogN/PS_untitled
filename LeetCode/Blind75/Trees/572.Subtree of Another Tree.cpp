#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

bool isSameTree(TreeNode* p, TreeNode* q) {
    if (!p || !q) return !p && !q;
    bool same = (p->val == q->val), l, r;
    l = isSameTree(p->left, q->left);
    r = isSameTree(p->right, q->right);
    return same && l && r;
}

void fillNodes(vector<TreeNode*>& nodes, TreeNode* root, int subVal) {
    if (!root) return;
    if (root->val == subVal) { nodes.push_back(root); }
    fillNodes(nodes, root->left, subVal);
    fillNodes(nodes, root->right, subVal);
}

bool isSubtree(TreeNode* root, TreeNode* subRoot) {
    bool result = false;
    vector<TreeNode*> nodes;
    fillNodes(nodes, root, subRoot->val);
    for (auto node : nodes) {
        result |= isSameTree(node, subRoot);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
