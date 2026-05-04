#include <iostream>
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
    void bfs(TreeNode* root, vector<int>& result) {
        queue<TreeNode*> q;
        q.push(root);
        int qsize;
        TreeNode* cur;

        while (!q.empty()) {
            qsize = q.size();
            result.push_back(q.front()->val);
            for (int i = 0; i < qsize; i++) {
                cur = q.front(); q.pop();
                if (cur->right) q.push(cur->right);
                if (cur->left) q.push(cur->left);
            }
        }
    }

    vector<int> rightSideView(TreeNode* root) {
        vector<int> result;
        if (!root) return result;
        bfs(root, result);
        return result;
    }
};

int main(int argc, const char * argv[]) {

}