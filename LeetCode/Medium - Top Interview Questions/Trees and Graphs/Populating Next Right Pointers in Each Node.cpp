#include <iostream>
#include <queue>
using namespace std;

class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};

Node* connect(Node* root) {
    if (!root) return root;
    Node* now;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            now = q.front(); q.pop();
            if (now->left) q.push(now->left);
            if (now->right) q.push(now->right);
            if (i == size - 1) { break; }
            now->next = q.front();
        }
    }
    return root;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
