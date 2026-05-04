struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};

class Solution {
public:
    bool hasCycle(ListNode *head) {
        if (!head) return false;
        ListNode * one = head, *two = head;
        while (two) {
            if (one->next) one = one->next;
            else return false;

            if (two->next) two = two->next;
            else return false;
            if (two->next) two = two->next;
            else return false;

            if (one == two) return true;
        }
        return false;
    }
};