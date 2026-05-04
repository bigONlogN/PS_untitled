#include <algorithm>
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
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (!head) return nullptr;
        vector<ListNode*> nodes;
        while (head) {
            nodes.push_back(head);
            head = head->next;
        }
        int n = nodes.size(), g_num = n / k, last_idx; // 나누어 떨어지는 그룹 수
        bool has_last_group = (n % k); // 나머지 마지막 그룹 유무
        // 각 그룹 마지막 인덱스 i
        for (int i = k - 1; i <= g_num * k - 1; i += k) {
            // connection between group
            if (i != g_num * k - 1) nodes[i - k + 1]->next = nodes[i + k];
            // connections inside group
            for (int j = i; j > i - k + 1; j--)
                nodes[j]->next = nodes[j-1];
        }
        if (has_last_group) {
            ListNode* cur = nodes[(g_num - 1) * k];
            cur->next = nodes[g_num * k];
        } else nodes[n - k]->next = nullptr;
        return nodes[k - 1];
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}