#include <algorithm>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <__ostream/basic_ostream.h>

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
    int checkBalance(TreeNode* root, bool& imbalance) {
        if (!root || imbalance) return 0;
        int ldepth = checkBalance(root->left, imbalance);
        int rdepth = checkBalance(root->right, imbalance);
        if (abs(ldepth - rdepth) > 1) imbalance = true;
        return max(ldepth, rdepth) + 1;
    }

    bool isBalanced(TreeNode* root) {
        bool imbalance = false;
        checkBalance(root, imbalance);
        return !imbalance;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}