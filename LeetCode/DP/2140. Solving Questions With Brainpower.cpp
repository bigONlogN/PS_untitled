#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    inline long long mostPoints(vector<vector<int>>& questions) {
        // 다음항에서 이전에 풀 수 있었던 문제들을 조회하려면 이전 모든 인덱스 순회 -> n^2(n==10^5) = 10^10 TLE
        // 이전항에서 다음 풀 수 있는 최초 문제 인덱스 바로 O(1) 조회 가능 -> 점화식이 dp[i] = dp[i+OO] 이므로 문제 인덱스 역순 순회 필요
        // dp[i] 를 i번째 문제부터 마지막 문제까지 풀거나 스킵하여 얻는 최대 점수로 가정
        int n = questions.size(), point, brain, nextIdx;
        long long solvePoint, skipPoint;
        vector<long long> dp(n + 1, 0);
        for (int i = n-1; i >=0; i--) {
            point = questions[i][0];
            brain = questions[i][1];
            nextIdx = i + brain + 1;
            solvePoint = point;
            if (nextIdx < n) solvePoint += dp[nextIdx];
            skipPoint = dp[i+1];
            dp[i] = max(solvePoint, skipPoint);
        }
        return dp[0];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
