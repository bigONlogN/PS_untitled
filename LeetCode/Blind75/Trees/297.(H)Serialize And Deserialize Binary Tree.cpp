#include <iostream>
#include <queue>
#include <sstream>
#define NULL_STR "null"
#define DELIMITER ','
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

void countDepth(TreeNode* root, int depth, int& maxDepth) {
    if (!root) return;
    maxDepth = max(maxDepth, depth);
    countDepth(root->left, depth + 1, maxDepth);
    countDepth(root->right, depth + 1, maxDepth);
}

string getString(vector<string>& vs) {
    string result = "[";
    for (int i = 0; i < vs.size(); i++) {
        result += vs[i];
        if (i != vs.size() - 1) { result += ","; }
    }
    result += "]";
    return result;
}

void sdfs(TreeNode* root, vector<string>& vs, int idx) {
    int vs_i = idx - 1;
    if (!root || vs_i > vs.size() -1) return;
    vs[vs_i] = to_string(root->val);
    if (root->left) sdfs(root->left, vs, idx * 2);
    if (root->right) sdfs(root->right, vs, idx * 2 + 1);
}

void sbfs(TreeNode* root, vector<string>& vs) {
    queue<TreeNode*> q;
    q.push(root);
    int qsize;
    while (!q.empty()) {
        qsize = q.size();
        for (int i = 0; i < qsize; i++) {
            root = q.front(); q.pop();
            vs.push_back(root ? to_string(root->val) : NULL_STR);
            if (root) {
                q.push(root->left);
                q.push(root->right);
            }
        }
    }
}

void removeLastNull(vector<string>& vs) {
    if (vs.size() < 2) return;
    while (vs.back() == NULL_STR)
        vs.pop_back();
}

// Encodes a tree to a single string.
string serialize(TreeNode* root) {
    // 문자열 벡터 vs 초기화
    vector<string> vs;
    // 문자열 벡터 vs에 B트리 업데이트
    sbfs(root, vs); // sdfs(root, vs, 1);
    // vs to string
    removeLastNull(vs);
    string rst = getString(vs);
    cout << rst << '\n';
    return rst;
}

struct BTree {
    TreeNode * root;
    static TreeNode pool[100001];
    int pCount;

    TreeNode* getNode() {
        TreeNode* node = &pool[pCount++];
        node->val = 0;
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }

    void init() {
        pCount = 0;
        root = getNode();
    }
};

BTree bt;

TreeNode* dbfs(const vector<string>& data, TreeNode* root) {
    if (data.empty() || data[0] == NULL_STR) return nullptr;
    queue<TreeNode*> q;
    root->val = stoi(data[0]);
    q.push(root);
    int qsize, idx = 1;
    string root_str;
    TreeNode* cur;

    // 값 할당한 자녀를 계속 이어주기
    while (!q.empty()) {
        qsize = q.size();
        for (int i = 0; i < qsize; i++) {
            cur = q.front(); q.pop();

            if (idx < data.size()) {
                if (data[idx] != NULL_STR) {
                    cur->left = bt.getNode();
                    cur->left->val = stoi(data[idx++]);
                    q.push(cur->left);
                } else
                    idx++; //cur->left = nullptr; // bt.getNode();
            }
            if (idx < data.size()) {
                if (data[idx] != NULL_STR) {
                    cur->right = bt.getNode();
                    cur->right->val = stoi(data[idx++]);
                    q.push(cur->right);
                } else
                    idx++; // cur->right = nullptr; // bt.getNode();
            }
        }
    }
    return root;
}

TreeNode* ddfs(const vector<string>& data, TreeNode* root, int idx) {
    int didx = idx - 1;
    if (didx > data.size() - 1) return nullptr;
    string token = data[didx];
    if (token == NULL_STR) return nullptr;
    root->val = stoi(token);
    root->left = ddfs(data, bt.getNode(), idx * 2);
    root->right = ddfs(data, bt.getNode(), idx * 2 + 1);
    return root;
}

vector<string> strProcess(string& data) {
    int dsize = data.size();
    string instr = data.substr(1, dsize - 2), token;
    stringstream ss(instr);
    vector<string> tokens;
    while (getline(ss, token, DELIMITER))
        tokens.push_back(token);
    return tokens;
}

// Decodes your encoded data to tree.
TreeNode* deserialize(string data) {
    bt.init();
    return dbfs(strProcess(data), bt.root);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
