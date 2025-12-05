#include <iostream>
#include <string>
#define ALPHABET_SIZE 26
#define START_ALPHABET 'a'
#define CHILDREN_MAX ALPHABET_SIZE
using namespace std;
int N, M;
string in;

struct Node {
    Node* children[CHILDREN_MAX];
    bool isEnd;
};

struct Trie {
    Node* root;
    Node pool[5000001];
    int nodeCnt = 0;

    Node* getCleanNode() {
        Node* newNode = &pool[nodeCnt++];
        newNode->isEnd = false;
        fill(newNode->children, newNode->children + CHILDREN_MAX, nullptr);
        return newNode;
    }

    void init() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    void insert(const string& word) {
        Node* cur = root, * leaf;
        for (const char& ch : word) {
            int idx = ch - START_ALPHABET;
            if (!cur->children[idx]) cur->children[idx] = getCleanNode();
            cur = cur->children[idx];
        }
        leaf = cur;
        leaf->isEnd = true;
    }

    bool search(const string& key) {
        Node* cur = root, * leaf;
        for (char ch : key) {
            int idx = ch - START_ALPHABET;
            if (!cur->children[idx]) return false;
            cur = cur->children[idx];
        }
        leaf = cur;
        return leaf->isEnd;
    }
};

Trie trie; // 함수 안에 정의하면 stack 에 쌓여서 메모리 초과

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    int result = 0;
    cin >> N >> M;
    trie.init();
    for (int i = 0; i < N; i++) {
        cin >> in;
        trie.insert(in);
    }
    for (int i = 0; i < M; i++) {
        cin >> in;
        if (trie.search(in)) result++;
    }
    cout << result << '\n';
    return 0;
}
