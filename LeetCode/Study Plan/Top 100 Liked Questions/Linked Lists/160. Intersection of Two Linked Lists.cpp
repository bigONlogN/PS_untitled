#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};

class Solution {
public:
    inline ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        unordered_set<ListNode*> nodes;
        ListNode* cur;
        int i = 0;
        while (headA && headB) {
            cur = (i % 2 == 0) ? headA : headB;
            if (nodes.count(cur)) return cur;
            nodes.insert(cur);
            (i % 2 == 0) ? headA = headA->next : headB = headB->next;
            i++;
        }
        while (headA) {
            if (nodes.count(headA)) return headA;
            nodes.insert(headA);
            headA = headA->next;
        }
        while (headB) {
            if (nodes.count(headB)) return headB;
            nodes.insert(headB);
            headB = headB->next;
        }
        return nullptr;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}