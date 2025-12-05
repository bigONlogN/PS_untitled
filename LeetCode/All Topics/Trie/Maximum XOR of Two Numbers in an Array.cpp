#include <iostream>
#include <string>
#include <vector>
#include <bitset>
using namespace std;

#define CHILDREN_MAX 2
#define DIGIT_MAX 31

struct Node {
    Node* children[CHILDREN_MAX];
};

struct Trie {
    Node* root;
    Node pool[2750000];
    int nodeCnt = 0;

    Node* getCleanNode() {
        return &pool[nodeCnt++];
    }

    void init() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    void insert(const int number) {
        Node* cur = root;
        bitset<DIGIT_MAX> bits(number);
        for (int i = bits.size() -1; i >= 0; i--) {
            bool idx = bits[i];
            if (!cur->children[idx]) cur->children[idx] = getCleanNode();
            cur = cur->children[idx];
        }
    }

    int findOpposite(const int number) {
        int temp = 0;
        Node* cur = root;
        bitset<DIGIT_MAX> bits(number);
        for (int i = bits.size() - 1; i >= 0; i--) {
            bool oidx = !bits[i];
            if (!cur->children[oidx]) oidx = !oidx;
            else temp |= 1 << i;
            cur = cur->children[oidx];
        }
        return temp;
    }
};

Trie trie; // 함수 안에 정의하면 stack 에 쌓여서 메모리 초과
inline int max(int a, int b) {
    return a > b ? a : b;
}

inline int findMaximumXOR(vector<int>& nums) {
    int result = 0;
    trie.init();
    for (int i = 0; i < nums.size(); i++) trie.insert(nums[i]);
    for (int i = 0; i < nums.size(); i++)
        result = max(result, trie.findOpposite(nums[i]));
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
