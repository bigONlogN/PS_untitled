#include<iostream>
#include<vector>
#include<string>
#include<queue>
#include<algorithm>
#define FAIL_MESSAGE "IMPOSSIBLE"
using namespace std;

int T, n, in, in2, m, zero_idgr_idx, cnt;
string result;
bool uncertain;

/*
 * https://storyofvector7.tistory.com/61
 * 1. 순서대로 (단방향)유향 그래프를 vector<> edge[] 로 생성
 * 2. 순서가 바뀐 그래프 연결을 업데이트 (4, 2)가 들어오면 2->4 연결 제거, 4->2 연결 추가
 * 3. indegree 0 이 되는 순서로 위상정렬 진행
 * 4. 중간에 indegree 0 이 되는게 없다면 사이클이 존재 -> 순위 정하기 불가
 */

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> T;
    while (T--) {
        cin >> n;
        result = "";
        uncertain = false;
        vector<int> teams;
        vector<int> edge[n+1];
        vector<int> indegree(n+1);
        queue<int> q;

        for (int i = 0; i < n; i++) {
            cin >> in;
            teams.push_back(in);
        }

        for (int i = 1; i < n; i++) {
            vector<int> neighbors(teams.begin() + i, teams.end());
            edge[teams[i-1]] = neighbors;
            for (auto neighbor: neighbors) {
                indegree[neighbor]++;
            }
        }

        cin >> m;
        for (int i = 0; i < m; i++) {
            cin >> in >> in2;
            if (find(edge[in].begin(), edge[in].end(), in2) != edge[in].end()) {
                edge[in2].push_back(in);
                edge[in].erase(std::remove(edge[in].begin(), edge[in].end(), in2), edge[in].end());
                indegree[in]++;
                indegree[in2]--;
            } else {
                edge[in].push_back(in2);
                edge[in2].erase(std::remove(edge[in2].begin(), edge[in2].end(), in), edge[in2].end());
                indegree[in2]++;
                indegree[in]--;
            }
        }

        for (int i = 1; i <= n; i++)
            if (indegree[i] == 0) q.push(i);

        cnt = 0;
        while (!q.empty()) {
            if (q.size() > 1) {
                uncertain = true;
                break;
            }

            cnt++;
            zero_idgr_idx = q.front();
            q.pop();
            result += to_string(zero_idgr_idx) + ' ';
            for (auto neighbor_idx : edge[zero_idgr_idx]) {
                if (--indegree[neighbor_idx] == 0) q.push(neighbor_idx);
            }
        }

        if (uncertain) {
            cout << '?' << '\n';
        } else if (cnt != n) {
            cout << FAIL_MESSAGE << '\n';
        } else {
            cout << result << '\n';
        }
    }
    return 0;
}
