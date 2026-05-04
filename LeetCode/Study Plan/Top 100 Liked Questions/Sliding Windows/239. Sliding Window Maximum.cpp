#include <algorithm>
#include <vector>
#include <deque>

using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        if (k == 1) return nums;
        deque<int> max_deque;
        vector<int> result;
        for (int r = 0; r < nums.size(); r++) {
            // 현재 값보다 작은 원소들 pop_back() -> 최대 원소를 front() 에 유지
            while (!max_deque.empty() && nums[max_deque.back()] < nums[r])
                max_deque.pop_back();
            max_deque.push_back(r);
            // 최근 k 개 이전 원소는 제거(윈도우 유지)
            if (max_deque.front() <= r - k) max_deque.pop_front();
            // 윈도우 내 오른쪽 인덱스가 첫 k개를 만족할 때부터 result 추가
            if (r + 1 >= k) result.push_back(nums[max_deque.front()]);
        }
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}