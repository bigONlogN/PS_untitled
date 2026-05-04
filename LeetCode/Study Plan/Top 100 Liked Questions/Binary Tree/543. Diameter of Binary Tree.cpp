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
    int result = 0;
    inline int maxDepth(TreeNode* root) {
        if (!root) return 0;
        int l = maxDepth(root->left);
        int r = maxDepth(root->right);
        result = max(result, l + r); // update diameter
        return 1 + max(l, r); // return maxDepth
    }

    inline int diameterOfBinaryTree(TreeNode* root) {
        maxDepth(root);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}