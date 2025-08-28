#include <cstdio>
#include <queue>
#include <climits>

using namespace std;

short T;
int M, in, minTop, maxTop;
auto cmp = [](int x, int y) { return x > y;};

void print_mid(int M) {
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, decltype(cmp)> minHeap(cmp);
    printf("%d\n", (M+1) / 2);

    for (int i = 1; i <= M; i++) {
        scanf("%d", &in);

        if (i % 2 == 1) {
            if (!minHeap.empty()) minTop = minHeap.top(); else minTop = INT_MAX;
            if (in > minTop) {
                minHeap.pop();
                minHeap.push(in);
                maxHeap.push(minTop);
            } else {
                maxHeap.push(in);
            }

            printf("%d ", maxHeap.top());
        } else {
            if (!maxHeap.empty()) maxTop = maxHeap.top(); else maxTop = INT_MIN;
            if (in < maxTop) {
                maxHeap.pop();
                maxHeap.push(in);
                minHeap.push(maxTop);
            } else {
                minHeap.push(in);
            }
        }
    }
}

int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d", &M);
        print_mid(M);
    }
    return 0;
}
