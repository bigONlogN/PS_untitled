#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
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

    void inorder(TreeNode* root, vector<TreeNode*>& nodes) {
        if (!root) return;
        nodes.push_back(root);
        inorder(root->left, nodes);
        inorder(root->right, nodes);
    }

    void flatten(TreeNode* root) {
        if (!root) return;
        vector<TreeNode*> nodes;
        inorder(root, nodes);
        TreeNode* cur;
        root = nodes[0];
        for (int i = 0; i < nodes.size(); ++i) {
            nodes[i]->left = nullptr;
            if (i != nodes.size() - 1) nodes[i]->right = nodes[i + 1];
        }
    }
};

int main(int argc, const char * argv[]) {
    Solution s;
}