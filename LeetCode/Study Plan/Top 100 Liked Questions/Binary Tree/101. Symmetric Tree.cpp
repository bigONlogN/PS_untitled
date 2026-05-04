#include <iostream>
#include <queue>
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

class Solution {
public:
    bool dfs(TreeNode* l, TreeNode* r) {
        if (!l && !r) return true;
        if ((!l && r) || (l && !r)) return false;
        if (l->val != r->val) return false;
        return dfs(l->left, r->right) && dfs(l->right, r->left);
    }

    bool isSymmetric(TreeNode* root) {
        return dfs(root->left, root->right);
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}