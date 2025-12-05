#define START_CH 'a'
#define MAX_CHAR 26

vector<int> emptyIdx, palinIdx;
struct Node {
    Node* children[MAX_CHAR];
    int widx = -1;
};

class Solution {
public:

// 현재 빈문자열도 true(팰린드롬)
static bool isPalin(const string &str, int s, int e) {
    int len = e - s + 1;
    if (len < 2) return true;
    bool result = true;
    for (int i = 0; i <= len/2; i++)
        if (str[s + i] != str[e - i]) { result = false; break; }
    return result;
}

struct Trie {
    Node* root;
    static Node pool[750000];
    int nodeCnt = 0;

    Node* getCleanNode() {
        Node* node = &pool[nodeCnt++];
        fill(node->children, node->children + MAX_CHAR, nullptr);
        node->widx = -1;
        return node;
    }

    void init() {
        nodeCnt = 0;
        root = getCleanNode();
    }

    void reverse_insert(const string& word, const int& widx) {
        int wlen = word.length();
        Node* cur = root;
        for (int i = wlen - 1; i >= 0; i--) {
            int idx = word[i] - START_CH;
            if (!cur->children[idx]) { cur->children[idx] = getCleanNode(); }
            cur = cur->children[idx];
        }
        cur->widx = widx;
    }

    void findFixPalind(const string& word, unordered_set<int>& targets, unordered_set<int>& rtargets) {
        Node* cur = root;
        int wlen = word.length();
        for (int i = wlen-1; i >= 0; i--) {
            int idx = word[i] - START_CH;
            cur = cur->children[idx];
            if (isPalin(word, i + 1, wlen -1)) findSamePalind(word, 0, i, targets);
            if (isPalin(word, 0, i-1)) findSamePalind(word, i, wlen - 1, rtargets);
        }
    }

    int findSamePalind(const string& word, int s, int e, unordered_set<int>& targets) {
        int wlen = e - s + 1;
        Node* cur = root;
        for (int i = s; i < s + wlen; i++) {
            int idx = word[i] - START_CH;
            if (!cur->children[idx]) return -1;
            cur = cur->children[idx];
        }
        int widx = cur->widx;
        if (widx != -1) targets.insert(widx);
        return widx;
    }
};

Trie trie; // 함수 안에 정의하면 stack 에 쌓여서 메모리 초과

inline vector<vector<int>> palindromePairs(vector<string>& words) {
    set<vector<int>> result;
    result.clear();
    emptyIdx.clear();
    palinIdx.clear();
    trie.init();
    for (int i = 0; i < words.size(); i++) {
        const string& s = words[i];
        if (s.empty()) {
            emptyIdx.push_back(i);
            continue;
        }
        trie.reverse_insert(s, i);
    }
    for (int i = 0; i < words.size(); i++) {
        string s = words[i];
        unordered_set<int> targets, rtargets;
        int palinCheck = trie.findSamePalind(s, 0, s.length()-1, targets);
        if (palinCheck == i) palinIdx.push_back(i);
        trie.findFixPalind(s, targets, rtargets);
        for (int tidx: targets)
            if (tidx != i) result.insert(vector<int>{ i, tidx });
        for (int tidx: rtargets)
            if (tidx != i) result.insert(vector<int>{ tidx, i });
    }
    for (int i = 0; i < palinIdx.size(); i++)
        for (int j = 0; j < emptyIdx.size(); j++) {
            result.insert(vector<int>{ palinIdx[i], emptyIdx[j] });
            result.insert(vector<int>{ emptyIdx[j], palinIdx[i] });
        }
    return vector<vector<int>>(result.begin(), result.end());
}
};

Node Solution::Trie::pool[750000];