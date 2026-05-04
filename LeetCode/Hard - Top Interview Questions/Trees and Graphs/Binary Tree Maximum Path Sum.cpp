#include <iostream>
#include <string>
#include <queue>
#include <climits>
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

int max_peak_sum = INT_MIN;

int recur(TreeNode* root) {
    int node_val = root->val;
    int left = root->left ? recur(root->left) : 0;
    int right = root->right ? recur(root->right) : 0;
    if (left < 0) left = 0;
    if (right < 0) right = 0;
    max_peak_sum = max(max_peak_sum, node_val + left + right);
    return node_val + max(left, right);
}

int maxPathSum(TreeNode* root) {
    recur(root);
    return max_peak_sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
