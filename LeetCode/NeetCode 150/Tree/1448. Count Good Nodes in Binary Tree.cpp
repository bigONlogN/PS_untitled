#include <algorithm>
#include <vector>
#include <queue>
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
    int result = 0;

    inline void preorder(TreeNode* root, int maxParent) {
        if (!root) return;
        if (root->val >= maxParent) result++;
        maxParent = max(maxParent, root->val);
        preorder(root->left, maxParent);
        preorder(root->right, maxParent);
    }

    int goodNodes(TreeNode* root) {
        preorder(root, -10001);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}