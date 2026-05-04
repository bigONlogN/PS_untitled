#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node* random;

    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

class Solution {
public:
    struct VNode {
        int r_idx; // point null: -1
        Node* nn;
        VNode(int _val) : r_idx(0), nn(new Node(_val)) {}
    };

    inline Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        vector<VNode> vn;
        unordered_map<Node*, int> p_to_i;
        Node* cur = head;
        int idx = 0, r_idx;
        while (cur) {
            p_to_i[cur] = idx++;
            vn.push_back(VNode{ cur->val });
            cur = cur->next;
        }
        cur = head;
        idx = 0;
        while (cur) {
            vn[idx++].r_idx = cur->random ? p_to_i[cur->random] : -1;
            cur = cur->next;
        }

        head = vn[0].nn;
        for (int i = 0; i < vn.size(); i++) {
            cur = vn[i].nn;
            // fill next pointer
            if (i != vn.size() - 1) cur->next = vn[i+1].nn;
            else cur->next = nullptr;
            // fill random pointer
            r_idx = vn[i].r_idx;
            if (r_idx != -1) cur->random = vn[r_idx].nn;
            else cur->random = nullptr;
        }
        return head;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}