#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define START_ALPHABET 'a'
#define CHILDREN_MAX 26
#define VISITED '*'

// minusWordCount()
// if (!child->count) { node->children[b_char - START_ALPHABET] = nullptr; return; }
// 단어를 모두 뽑아낸 트라이 가지를 가지치기 해줘야 성능이 대폭 향상
struct Node {
    Node* children[CHILDREN_MAX];
    string word;
    int count = 0;
};

struct Trie {
    Node* root;
    Node pool[7501];
    int nodeCnt = 0;

    Node* getCleanNode() {
        return &pool[nodeCnt++];
    }

    void init() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    Node* getChild(Node* cur, const char ch) {
        return cur->children[ch - START_ALPHABET];
    }

    void insert(const string& word) {
        Node* cur = root;
        cur->count++;
        for (const char& ch : word) {
            int idx = ch - START_ALPHABET;
            if (!cur->children[idx]) cur->children[idx] = getCleanNode();
            cur = cur->children[idx];
            cur->count++;
        }
        cur->word = word;
    }

    void minusWordCount(const string& word) {
        Node* cur = root;
        cur->count--;
        for (const char& ch : word) {
            int idx = ch - START_ALPHABET;
            if (cur->children[idx]) cur = cur->children[idx];
            cur->count--;
        }
    }
};

Trie trie; // 함수 안에 정의하면 stack 에 쌓여서 메모리 초과
int N, M, max_size = 0;
vector<string> result;

inline void dfs(vector<vector<char>>& board, int r, int c, Node* node, int depth) {
    if (r < 0 || r >= N || c < 0 || c >= M || board[r][c] == VISITED || depth > 10) return;
    char b_char = board[r][c];
    Node* child = trie.getChild(node, b_char);
    if (!child) return;
    string& node_word = child->word;
    if (!node_word.empty()) {
        result.push_back(node_word);
        trie.minusWordCount(node_word);
        node_word.clear();
    }
    if (!child->count) { node->children[b_char - START_ALPHABET] = nullptr; return; }
    board[r][c] = VISITED;
    dfs(board, r, c + 1, child, depth + 1);
    dfs(board, r + 1, c, child, depth + 1);
    dfs(board, r, c - 1, child, depth + 1);
    dfs(board, r - 1, c, child, depth + 1);
    board[r][c] = b_char;
}

inline vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
    N = board.size();
    M = board[0].size();
    trie.init();
    for (const string& word : words)
        trie.insert(word);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            dfs(board, i, j, trie.root, 1);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
