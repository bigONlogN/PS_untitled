#include <iostream>
#include <queue>
using namespace std;

class MedianFinder {
public:
    struct Cmp {
        bool operator()(const int& x, const int& y) const {
            return x > y;
        }
    };
    priority_queue<int, vector<int>, Cmp> minHeap; // large value
    priority_queue<int> maxHeap; // small value
    int cnt = 0, minTop, maxTop;

    inline MedianFinder() {
        while (!minHeap.empty()) minHeap.pop();
        while (!maxHeap.empty()) maxHeap.pop();
    }

    inline void addNum(int num) {
        cnt++;
        if (cnt % 2) {
            minTop = minHeap.empty() ? INT_MAX : minHeap.top();
            if (num > minTop) {
                minHeap.pop();
                minHeap.push(num);
                maxHeap.push(minTop);
            } else maxHeap.push(num);
        } else {
            maxTop = maxHeap.empty() ? INT_MIN : maxHeap.top();
            if (num < maxTop) {
                maxHeap.pop();
                maxHeap.push(num);
                minHeap.push(maxTop);
            } else minHeap.push(num);
        }
    }

    inline double findMedian() {
        bool isOdd = (minHeap.size() + maxHeap.size()) % 2;
        return isOdd ? maxHeap.top() : (minHeap.top() + maxHeap.top()) / 2.0;
    }
};

int main() {

    return 0;
}