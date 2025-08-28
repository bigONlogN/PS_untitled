#include <iostream>
#include <string>
#define NUM_SIZE 10
#define START_NUM '0'
#define CHILDREN_MAX NUM_SIZE
using namespace std;
int t, n;
string in;

struct Node {
    Node* children[CHILDREN_MAX];
    bool isEnd;
    bool hasChildren;
};

struct Trie {
    Node* root;
    Node pool[100001];
    int nodeCnt = 0;

    Node* getCleanNode() {
        Node* newNode = &pool[nodeCnt++];
        newNode->isEnd = false;
        newNode->hasChildren = false;
        fill(newNode->children, newNode->children + CHILDREN_MAX, nullptr);
        return newNode;
    }

    void init() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    bool insert(const string& word) {
        Node* cur = root, * leaf;
        int idx;
        bool consistent = true;
        for (const char& ch : word) {
            idx = ch - START_NUM;
            if (!cur->children[idx]) cur->children[idx] = getCleanNode();
            cur->hasChildren = true;
            if (cur->isEnd) consistent = false;
            cur = cur->children[idx];
        }
        leaf = cur; leaf->isEnd = true;
        return consistent && !leaf->hasChildren;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> t;
    Trie trie;
    while (t--) {
        trie.init();
        bool consistent = true;
        cin >> n;
        for (int i = 0; i < n; i++) {
            cin >> in;
            if (consistent && !trie.insert(in))
                consistent = false;
        }
        cout << (consistent ? "YES" : "NO") << '\n';
    }
    return 0;
}
