#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;

#define OFFSET 10000

struct CompareAsc {
    bool operator()(int a, int b) const {
        return a > b;
    }
};

auto compare_asc = [](int a, int b) {
    return a > b; // a가 b보다 크면 순서를 바꿔라 -> 오름차순
};
priority_queue<int, vector<int>, decltype(compare_asc)> pq;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        vector<int> result;
        unordered_set<int> s;
        unordered_map<int, vector<int>> count_to_num;
        s.clear(); count_to_num.clear(); result.clear();
        while (!pq.empty()) pq.pop();
        int num_to_count[20001], count;
        fill(num_to_count, num_to_count+20001, 0);
        for (int i = 0; i < nums.size(); i++) {
            num_to_count[nums[i] + OFFSET]++;
            s.insert(nums[i]);
        }
        for (auto num: s) {
            count = num_to_count[num + OFFSET];
            count_to_num[count].push_back(num);
            // cout << "count: " << count << ", num: " << num << '\n';
            pq.push(count);
            while (pq.size() > k) pq.pop();
        }
        while (!pq.empty()) {
            int pq_count = pq.top();
            vector<int> same_count_nums = count_to_num[pq_count];
            result.insert(result.end(), same_count_nums.begin(), same_count_nums.end());
            pq.pop();
            while (!pq.empty() && pq.top() == pq_count) { pq.pop(); }
        }
        return result;
    }
};