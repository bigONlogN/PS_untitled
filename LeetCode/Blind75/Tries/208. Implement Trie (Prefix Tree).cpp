#define CHILDREN_MAX 26
#define START 'a'


struct Node {
    Node* children[CHILDREN_MAX];
    bool isEnd;
};

class Trie {
public:
    Node *root;
    static Node pool[40001];
    int nodeCnt = 0;

    Node* getCleanNode() {
        Node* newNode = &pool[nodeCnt++];
        fill(newNode->children, newNode->children + CHILDREN_MAX, nullptr);
        newNode->isEnd = false;
        return newNode;
    }

    Trie() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    void insert(string word) {
        Node* cur = root;
        for (int i = 0; i < word.length(); i++) {
            int idx = word[i] - START;
            if (!cur->children[idx]) cur->children[idx] = getCleanNode();
            cur = cur->children[idx];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        Node* leaf = startsWithNode(word);
        if (!leaf) return false;
        return leaf->isEnd;
    }

    Node* startsWithNode(string& prefix) {
        Node* cur = root;
        for (int i = 0; i < prefix.length(); i++) {
            int idx = prefix[i] - START;
            if (!cur->children[idx]) return nullptr;
            cur = cur->children[idx];
        }
        return cur;
    }

    bool startsWith(string prefix) {
        return startsWithNode(prefix);
    }
};

Node Trie::pool[40001];

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */