#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
int N, M, V, a, b;
vector<int> v[1001];
bool vst[1001], vst2[1001], in[1001];

void dfs(int n) {
    vst[n] = true;
    cout << n << ' ';

    for (int i = 0; i < v[n].size(); i++)
        if (vst[v[n][i]] == false)
            dfs(v[n][i]);
}

void bfs(int n) {
    queue<int> q;

    q.push(n);
    vst2[n] = true;

    while (!q.empty()) {
        n = q.front();
        q.pop();

        for (int i = 0; i < v[n].size(); i++)
            if (vst2[v[n][i]] == false) {
                q.push(v[n][i]);
                vst2[v[n][i]] = true;
            }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N >> M >> V;

    for (int i = 0; i < M; i++)
    {
        cin >> a >> b;
        in[a] = true;
        in[b] = true;

        v[a].push_back(b);
        v[b].push_back(a);
    }

    for(int i = 1; i <= 1000; i++)
        if(in[i] == true)
            sort(v[i].begin(), v[i].end());

    dfs(V);
    cout << '\n';
    bfs(V);
    for(int i = 1; i <= N; i++) cout << vst[i] << '\n'

    return 0;
}
