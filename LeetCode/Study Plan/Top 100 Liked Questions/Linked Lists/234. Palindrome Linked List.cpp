#include <iostream>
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
    inline bool isPalindrome(ListNode* head) {
        vector<int> v;
        while (head) {
            v.push_back(head->val);
            head = head->next;
        }
        int n = v.size(), e = n - 1;
        for (int i = 0; i < n/2; i++)
            if (v[i] != v[e--]) return false;
        return true;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}