#include <iostream>
using namespace std;

class Solution {
public:
    struct Cmp {
        bool operator()(const int& x, const int& y) const {
            return x > y;
        }
    };
    priority_queue<int, vector<int>, Cmp> minHeap;

    int findKthLargest(vector<int>& nums, int k) {
        for (int i = 0; i < nums.size(); i++) {
            minHeap.push(nums[i]);
            if (minHeap.size() > k) minHeap.pop();
        }
        return minHeap.top();
    }
};

int main(int argc, const char * argv[]) {

}