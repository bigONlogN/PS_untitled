#include <iostream>
#include <queue>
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
    ListNode* swapPairs(ListNode* head) {
        vector<ListNode*> nodes;
        ListNode* cur = head;
        while (cur) {
            nodes.push_back(cur);
            cur = cur->next;
        }
        if (nodes.size() < 2) return head;

        for (int i = 1; i < nodes.size(); i += 2)
            swap(nodes[i], nodes[i-1]);
        head = nodes[0];
        cur = head;
        for (int i = 1; i < nodes.size(); i++) {
            cur->next = nodes[i];
            cur = cur->next;
        }
        cur->next = nullptr;
        return head;
    }
};

int main(int argc, const char * argv[]) {

}