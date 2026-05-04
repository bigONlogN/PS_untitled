#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    void reorderList(ListNode* head) {
        vector<ListNode*> nodes;
        while (head) {
            nodes.push_back(head);
            head = head->next;
        }
        int size = nodes.size(), s = 0, e = size - 1;
        if (size <= 2) return;
        nodes[size/2]->next = nullptr;
        nodes[e]->next = nodes[0];
        while (s < e) {
            if (nodes[s]->next) nodes[s++]->next = nodes[e];
            if (s < e && nodes[e]->next) nodes[e--]->next = nodes[s];
        }
    }
};