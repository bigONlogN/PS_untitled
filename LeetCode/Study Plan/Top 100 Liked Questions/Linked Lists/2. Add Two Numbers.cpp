#include <iostream>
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* head, * cur;
        int l1v, l2v, sum, carry;
        head = new ListNode();
        cur = head;
        while (l1 || l2) {
            l1v = l1 == nullptr ? 0 : l1->val;
            l2v = l2 == nullptr ? 0 : l2->val;
            sum = carry + l1v + l2v;
            carry = sum > 9 ? 1 : 0;
            cur->val = sum > 9 ? sum - 10 : sum;
            if (l1) l1 = l1->next;
            if (l2) l2 = l2->next;
            if (l1 || l2) {
                cur->next = new ListNode();
                cur = cur->next;
            }
        }
        if (carry) {
            cur->next = new ListNode();
            cur->next->val = 1;
        }
        return head;
    }
};

int main(int argc, const char * argv[]) {

}