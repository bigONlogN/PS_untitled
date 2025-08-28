#include <iostream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

#define ALPHABET 26
#define MAX_CHAR 10000
#define MAX_SENTENCE 1000000
#define START_ALPHA 'a'

struct Node {
    Node * children[ALPHABET];
    string word;
};

struct Trie {
    Node * root;
    static Node pool[MAX_CHAR];
    int pCount;

    Node* getNode() {
        Node* node = &pool[pCount++];
        fill(node->children, node->children + ALPHABET, nullptr);
        node->word = "";
        return node;
    }

    void init() {
        pCount = 0;
        root = getNode();
    }

    void insert(const string& word, const int didx) {
        Node* cur = root;
        int len = word.length();
        for (int i = 0; i < len; i++) {
            int idx = word[i] - START_ALPHA;
            if (!cur->children[idx]) { cur->children[idx] = getNode(); }
            cur = cur->children[idx];
        }
        cur->word = word;
    }

    string findDicword(const string& word) {
        Node* cur = root;
        int len = word.length();
        for (int i = 0; i < len; i++) {
            int idx = word[i] - START_ALPHA;
            if (!cur->children[idx]) return "";
            cur = cur->children[idx];
            if (!cur->word.empty()) { return cur->word; }
        }
        return word;
    }
};

Trie trie;

string replaceWords(vector<string>& dictionary, string sentence) {
    vector<string> words;
    string word, result;
    result.reserve(MAX_SENTENCE);
    stringstream ss(sentence);
    trie.init();
    for (int i = 0; i < dictionary.size(); i++)
        trie.insert(dictionary[i], i);
    while (getline(ss, word, ' '))
        words.push_back(word);
    for (int i = 0; i < words.size(); i++) {
        word = trie.findDicword(words[i]);
        word.empty() ? result += words[i] + " " : result += word + " ";
    }
    result.pop_back();
    return result;
}

Node Trie::pool[MAX_CHAR];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    // ["a","b","c"] "aadsfasf absbs bbab cadsfafs"
    // Out: "c c b c"
    // Expected: "a a b c"
    return 0;
}
