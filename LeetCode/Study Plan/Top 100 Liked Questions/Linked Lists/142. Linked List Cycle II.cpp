#include <iostream>
#include <unordered_set>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};

class Solution {
public:
    inline ListNode *detectCycle(ListNode *head) {
        unordered_set<ListNode *> s;
        ListNode *node = head;
        while (node) {
            if (!s.count(node)) s.insert(node);
            else break;
            node = node->next;
        }
        return node;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}