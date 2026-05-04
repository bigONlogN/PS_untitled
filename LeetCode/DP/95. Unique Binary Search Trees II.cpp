class Solution {
public:
    vector<TreeNode*> recur(int start, int end) {
        if (start > end) return vector<TreeNode*>({nullptr});

        vector<TreeNode*> result;
        TreeNode* root;
        for (int r = start; r <= end; r++) { // start == end 일 때 lefttrees,righttrees 는 nullptr 1개를 원소로 가지는 벡터(nullptr 원소없는 빈 벡터를 반환하면 반복문이 실행되지 않아 root 노드 추가가 안됨)
            vector<TreeNode*> lefttrees = recur(start, r-1);
            vector<TreeNode*> righttrees = recur(r+1, end);
            for (TreeNode* left : lefttrees)
                for (TreeNode* right : righttrees) {
                    root = new TreeNode(r, left, right);
                    result.push_back(root);
                }
        }
        return result;
    }

    vector<TreeNode*> generateTrees(int n) {
        return recur(1, n);
    }
};