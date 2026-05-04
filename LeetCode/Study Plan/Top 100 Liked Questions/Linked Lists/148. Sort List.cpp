#include <iostream>
#include <unordered_set>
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
    struct Node {
        int val;
        ListNode * p;
    };

    inline ListNode* sortList(ListNode* head) {
        if (!head) return nullptr;
        vector<Node> nv;
        while (head) {
            nv.push_back(Node{ head->val, head });
            head = head->next;
        }
        sort(nv.begin(), nv.end(), [](const Node& a, const Node& b) {
            return a.val < b.val;
        });
        head = nv[0].p;
        ListNode* cur;
        for (int i = 0; i < nv.size(); i++) {
            cur = nv[i].p;
            if (i != nv.size() - 1) cur->next = nv[i+1].p;
            else cur->next = nullptr;
        }
        return head;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}