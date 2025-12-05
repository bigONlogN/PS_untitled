#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

#define MAX_CHAR 150000

struct Node {
    unordered_map<char, Node*> children;
    bool wEnd;
};

struct Trie {
    Node * root;
    static Node pool[MAX_CHAR];
    int pCount;

    Node* getNode() {
        Node* node = &pool[pCount++];
        node->children.clear();
        node->wEnd = false;
        return node;
    }

    void init() {
        pCount = 0;
        root = getNode();
    }

    void insert(const string& word) {
        Node* cur = root;
        int len = word.length();
        for (int i = 0; i < len; i++) {
            char ck = word[i];
            if (!cur->children.count(ck)) { cur->children[ck] = getNode(); }
            cur = cur->children[ck];
        }
        cur->wEnd = true;
    }

    bool search(const string& word, const int wi, Node* cur) {
        int wlen = word.length();
        if (wi >= wlen) { return false; }
        char ck = word[wi];
        Node* next;
        if (ck != '.') {
            if (!cur->children.count(ck)) return false;
            next = cur->children[ck];
            if (wi == wlen - 1 && next->wEnd) return true;
            return search(word, wi + 1, next);
        } else {
            for (auto child : cur->children) {
                next = child.second;
                if (wi == wlen - 1 && next->wEnd) return true;
                if (search(word, wi + 1, next)) return true;
            }
            return false;
        }
    }
};

Trie trie;

WordDictionary() {
    trie.init();
}

void addWord(string word) {
    trie.insert(word);
}

bool search(string word) {
    return trie.search(word, 0, trie.root);
}

Node Trie::pool[MAX_CHAR];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    return 0;
}
