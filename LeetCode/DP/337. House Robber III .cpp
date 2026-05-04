#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>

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
    pair<int, int> post(TreeNode* root) {
        if (!root) return pair<int, int>(0, 0);
        pair<int, int> leftsubtree = post(root->left);
        pair<int, int> rightsubtree = post(root->right);
        int cur_select = leftsubtree.first + rightsubtree.first + root->val;
        int cur_not_select = max(leftsubtree.first, leftsubtree.second) + max(rightsubtree.first, rightsubtree.second);
        return make_pair(cur_not_select, cur_select);
    }

    int rob(TreeNode* root) {
        pair<int, int> result = post(root);
        return max(result.first, result.second);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
