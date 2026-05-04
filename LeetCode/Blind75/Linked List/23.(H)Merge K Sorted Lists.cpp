#include <iostream>
#include <algorithm>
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
        ListNode *p;
    };

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        vector<Node> nodes;
        auto newEnd = remove_if(lists.begin(), lists.end(), [](ListNode* node) {
            return !node;
        });
        lists.erase(newEnd, lists.end());
        if (lists.empty()) return nullptr;

        for (ListNode* s_node : lists)
            while (s_node) {
                // cout << s_node->val << ' ';
                nodes.push_back({ s_node->val, s_node });
                s_node = s_node->next;
            }
        // cout << '\n';

        sort(nodes.begin(), nodes.end(), [](Node& a, Node& b) {
            return a.val < b.val;
        });

        ListNode* cur = nodes[0].p;
        for (int i = 1; i < nodes.size(); i++) {
            // cout << cur->val << " ";
            cur->next = nodes[i].p;
            cur = cur->next;
        }
        cur->next = nullptr;
        return nodes[0].p;
    }
};

int main() {

    return 0;
}