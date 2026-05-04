#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <bitset>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

ListNode* reverseList(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode* rHead, *preHead = nullptr;
    while (head) {
        rHead = new ListNode(head->val, preHead);
        preHead = rHead;
        head = head->next;
    }
    return rHead;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    countBits(30);
    return 0;
}
