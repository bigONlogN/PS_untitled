#include <iostream>
#include <algorithm>
#include <bitset>
#include <climits>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

bool dfs(TreeNode* root, long long left_max, long long right_min) {
    int rval = root->val;
    if (rval >= left_max || rval <= right_min) return false;
    bool l = true, r = true;
    if (root->left)
        l = dfs(root->left, rval, right_min);
    if (root->right)
        r = dfs(root->right, left_max, rval);
    return l && r;
}

// left subtree는 left_max 보다 작은 값만 와야하고, right subtree는 right_min 보다 큰 값만 와야함
bool isValidBST(TreeNode* root) {
    return dfs(root, LLONG_MAX, LLONG_MIN);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    return 0;
}
