#define ALPHABET 26
#define MAX_CHAR 65
#define START_ALPHA 'a'

struct Node {
    Node * children[ALPHABET];
    int val;
};

class MapSum {
public:

    struct Trie {
        Node * root;
        static Node pool[MAX_CHAR];
        int pCount;

        Node* getNode() {
            Node* node = &pool[pCount++];
            fill(node->children, node->children + ALPHABET, nullptr);
            node->val = 0;
            return node;
        }

        void init() {
            pCount = 0;
            root = getNode();
        }

        void insert(const string& word, const int val) {
            Node* cur = root;
            int len = word.length();
            for (int i = 0; i < len; i++) {
                int idx = word[i] - START_ALPHA;
                if (!cur->children[idx]) { cur->children[idx] = getNode(); }
                cur = cur->children[idx];
                cur->val += val;
            }
        }

        int sum(const string& word) {
            Node* cur = root;
            int len = word.length(), sum = 0;
            for (int i = 0; i < len; i++) {
                int idx = word[i] - START_ALPHA;
                if (!cur->children[idx]) return 0;
                cur = cur->children[idx];
            }
            return cur->val;
        }
    };

    Trie trie;
    unordered_map<string, int> v_map;

    MapSum() {
        trie.init();
        v_map.clear();
    }

    void insert(string key, int val) {
        int temp = val;
        if (v_map.find(key) != v_map.end()) val -= v_map[key];
        v_map[key] = temp;
        trie.insert(key, val);
    }

    int sum(string prefix) {
        return trie.sum(prefix);
    }
};

Node MapSum::Trie::pool[MAX_CHAR];
/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */