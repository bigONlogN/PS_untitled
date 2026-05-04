#include <iostream>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        // 앞->뒤 정순 순회하면서 사용된 패스 적용을 확인하려면 이전 30일을 모두 조회 해야함(비효율)
        // 뒤->앞 역순 순회하면 현재 i 의 7일패스, 30일패스 사용 여부에 따라 dp[i] = dp[i+7], dp[i] = dp[i+30] 등 날짜(인덱스) 큰 항이 먼저 업데이트되는 점화식으로 구현이 가능

        // init
        int maxDay = days.back(), minDay = days[0], n = days.size(), day_1, day_7, day_30, cost_1, cost_7, cost_30;
        vector<int> dp(maxDay + 1, INT_MAX);
        vector<bool> exist(maxDay + 1, false);
        for (int i = 0; i < n; i++) exist[days[i]] = true;

        // transfer
        for (int d = maxDay; d >= minDay; d--) {
            // 여행일 아닌 날(non traveling day)
            if (!exist[d]) {
                dp[d] = dp[d+1];
                continue;
            }

            // 여행일(traveling day)
            day_1 = d + 1; day_7 = d + 7; day_30 = d + 30;
            cost_1 = costs[0]; cost_7 = costs[1]; cost_30 = costs[2];
            if (day_1 <= maxDay && dp[day_1] != INT_MAX) cost_1 += dp[day_1];
            if (day_7 <= maxDay && dp[day_7] != INT_MAX) cost_7 += dp[day_7];
            if (day_30 <= maxDay && dp[day_30] != INT_MAX) cost_30 += dp[day_30];
            dp[d] = min({cost_1, cost_7, cost_30});
        }
        return dp[minDay];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
