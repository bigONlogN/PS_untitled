#include <iostream>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


TreeNode* recursionTree(vector<int>& pre, vector<int>& in, int pl, int pr, int inl, int inr) {
    if (pl > pr || inl > inr) return nullptr;
    int root_val = pre[0], inroot_i;

    for (int i = inl; i <= inr; i++)
        if (in[i] == root_val) { inroot_i = i; break; }

    int pre_left_children = inroot_i - inl;

    TreeNode* root = new TreeNode(root_val);
    root -> left = recursionTree(pre, in, 1, pl + pre_left_children, inl, inroot_i -1);
    root -> right = recursionTree(pre, in, pl + pre_left_children + 1, pr, inroot_i + 1, inr);
    return root;
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    int len = preorder.size();
    recursionTree(preorder, inorder, 0, len-1, 0, len-1);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);



    return 0;
}
