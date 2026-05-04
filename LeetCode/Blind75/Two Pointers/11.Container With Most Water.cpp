#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int max_area = 0, s = 0, e = height.size() - 1;
        short pre_s_h = 0, pre_e_h = 0;
        while (s < e) {
            if (height[s] > height[e]) {
                while (s < e && pre_e_h >= height[e]) e--; // e 감소
                pre_e_h = height[e];
            } else {
                while (s < e && pre_s_h >= height[s]) s++; // s 증가
                pre_s_h = height[s];
            }
            max_area = max(max_area, min(height[s], height[e]) * (e - s));
        }
        return max_area;
    }
};
