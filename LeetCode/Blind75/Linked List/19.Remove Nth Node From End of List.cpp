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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        vector<ListNode*> parr;
        while (head) {
            parr.push_back(head);
            head = head->next;
        }
        if (parr.size() == 1) return nullptr;
        int idx = parr.size() - n; // 맨앞에서 0인덱스부터 시작하는 인덱스로 변경
        if (!idx) return parr[1];
        else if (idx == parr.size() - 1) parr[idx-1]->next = nullptr;
        else parr[idx-1]->next = parr[idx+1];
        return parr[0];
    }
};