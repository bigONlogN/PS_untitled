#include <algorithm>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

class Solution {
public:
    struct STONE {
        int w, i;
    };

    struct Cmp {
        bool operator()(const STONE& x, const STONE& y) const {
            return x.w < y.w;
        }
    };
    priority_queue<STONE, vector<STONE>, Cmp> maxHeap; // largest top

    int lastStoneWeight(vector<int>& stones) {
        // 윈도우가 아닌 전체구간내 최대값 2개(n개) -> heap -> top(): 최대
        // 사이즈 w 윈도우에선 deque
        // remove 하지 않고, bool destroy[] true 는 스킵
        // 모두 순회 시, stack 에 1개만 남거나(top() 리턴) empty()(0 리턴) 이면 종료
        int n = stones.size(), h1, h1i, h2, h2i;
        stack<int> i_s;
        vector<int> destroy(n, false);

        while (true) {
            for (int i = 0; i < stones.size(); i++)
                if (!destroy[i]) maxHeap.push(STONE{stones[i], i});
            if (maxHeap.size() == 1) return maxHeap.top().w;
            if (maxHeap.size() == 0) return 0;

            h1 = maxHeap.top().w;
            h1i = maxHeap.top().i;
            maxHeap.pop();
            h2 = maxHeap.top().w;
            h2i = maxHeap.top().i;
            maxHeap.pop();

            if (h1 != h2) {
                stones.push_back(h1 - h2);
                destroy.push_back(false);
            }
            destroy[h1i] = true;
            destroy[h2i] = true;
            while (!maxHeap.empty()) maxHeap.pop();
        }
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}