#include <iostream>
#include <algorithm>
#include <vector>

#define CHILDREN_MAX 26
#define START 'a'
using namespace std;

struct Node {
    Node* children[CHILDREN_MAX];
    bool isEnd;
};

class Solution {
public:
    Node* root;
    static Node pool[201];
    int nodeCnt = 0;

    void init() {
        root = getCleanNode();
    }

    Node* getCleanNode() {
        Node* newNode = &pool[nodeCnt++];
        fill(newNode->children, newNode->children + CHILDREN_MAX, nullptr);
        newNode->isEnd = false;
        return newNode;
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

    string find_prefix() {
        string prefix = "";
        Node* cur = root;
        while (cur) {
            char ch;
            int ch_num = 0;
            for (int i = 0; i < CHILDREN_MAX; i++) {
                if (cur->children[i]) {
                    ch_num++;
                    ch = START + i;
                }
            }
            if (ch_num == 1) {
                prefix += ch;
                cur = cur->children[ch - START];
                if (cur->isEnd) break;
            } else break;
        }
        return prefix;
    }

    string longestCommonPrefix(vector<string>& strs) {
        init();
        for (string word : strs) {
            if (word.empty()) return "";
            insert(word);
        }
        return find_prefix();
    }
};

Node Solution::pool[201];


int main(int argc, const char * argv[]) {
    Solution s;

}