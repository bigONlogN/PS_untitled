#include <iostream>
#include <string>
#include <queue>
using namespace std;

#define MAX_COURSES 2000

// prerequisites 가 없는 노드들은 우선순위가 따로 없으므로 모두 indegree 가 0, 모두 depth 0에서 큐에 넣을 수 있음
inline bool topology_bfs(const vector<int> edge[], vector<int>& indegree, int& numCourses) {
    queue<int> q;
    for (int i = 0; i < numCourses; i++)
        if (!indegree[i]) q.push(i);

    int course;
    while (!q.empty()) {
        course = q.front(); q.pop();
        numCourses--;
        for (auto next: edge[course])
            if (--indegree[next] == 0) q.push(next);
    }
    return !numCourses;
}

// 비정상 코드 -> 이렇게는 동작하지 않음
void topology_dfs(const vector<int> edge[], vector<int>& indegree, vector<bool>& visited, int& numCourses, int cur) {
    visited[cur] = true;
    numCourses--;
    for (auto next: edge[cur])
        if (--indegree[next] == 0 && !visited[next])
            topology_dfs(edge, indegree, visited, numCourses, next);
}

inline bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<int> edge[MAX_COURSES];
    vector<int> indegree(numCourses, 0);
    for (int i = 0; i < prerequisites.size(); i++) {
        int course = prerequisites[i][0], preCourse = prerequisites[i][1];
        indegree[course]++;
        edge[preCourse].push_back(course);
    }
    return topology_bfs(edge, indegree, numCourses);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
