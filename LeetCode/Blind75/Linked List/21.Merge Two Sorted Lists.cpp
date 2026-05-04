#include <iostream>
#include <vector>
#include <unordered_set>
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
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if (!list1) return list2;
        if (!list2) return list1;
        vector<ListNode*> nodes1, nodes2;
        while (list1) {
            nodes1.push_back(list1);
            list1 = list1->next;
        }
        while (list2) {
            nodes2.push_back(list2);
            list2 = list2->next;
        }
        int i1 = 0, i2 = 0, last1 = nodes1.size() - 1, last2 = nodes2.size() - 1;
        ListNode* newList = nodes1[i1]->val < nodes2[i2]->val ? nodes1[i1++] : nodes2[i2++], *start = newList;;

        while (i1 <= last1 || i2 <= last2) {
            if (i1 > last1) {
                while (i2 <= last2) {
                    newList->next = nodes2[i2++];
                    newList = newList->next;
                }
                break;
            }
            if (i2 > last2) {
                while (i1 <= last1) {
                    newList->next = nodes1[i1++];
                    newList = newList->next;
                }
                break;
            }
            while (i1 <= last1 && i2 <= last2) {
                int val1 = nodes1[i1]->val, val2 = nodes2[i2]->val;
                if (val1 < val2) {
                    newList->next = nodes1[i1++];
                    newList = newList->next;
                } else {
                    newList->next = nodes2[i2++];
                    newList = newList->next;
                }
            }
        }
        return start;
    }
};